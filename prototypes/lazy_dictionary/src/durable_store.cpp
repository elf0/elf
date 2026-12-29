#include "elf/durable_store.hpp"

#include <algorithm>
#include <cerrno>
#include <cstdio>
#include <cstring>
#include <fstream>
#include <limits>
#include <set>
#include <stdexcept>
#include <system_error>

#ifndef _WIN32
#include <fcntl.h>
#include <sys/stat.h>
#include <unistd.h>
#endif

namespace elf::chat {
namespace {
constexpr char kMagic[] = {'E','L','F','D','S','0','0','1'};
constexpr std::uint32_t kFormatVersion = 1;

void put_u32(std::vector<std::uint8_t>& out, std::uint32_t v) {
    for (int i = 3; i >= 0; --i) out.push_back(static_cast<std::uint8_t>(v >> (i * 8)));
}
void put_u64(std::vector<std::uint8_t>& out, std::uint64_t v) {
    for (int i = 7; i >= 0; --i) out.push_back(static_cast<std::uint8_t>(v >> (i * 8)));
}
void put_string(std::vector<std::uint8_t>& out, const std::string& s) {
    put_u32(out, static_cast<std::uint32_t>(s.size()));
    out.insert(out.end(), s.begin(), s.end());
}
std::uint32_t crc32(const std::uint8_t* data, std::size_t size) {
    std::uint32_t crc = 0xffffffffu;
    for (std::size_t i = 0; i < size; ++i) {
        crc ^= data[i];
        for (int bit = 0; bit < 8; ++bit)
            crc = (crc >> 1) ^ (0xedb88320u & (0u - (crc & 1u)));
    }
    return ~crc;
}

bool write_all(int fd, const std::uint8_t* data, std::size_t size) {
    while (size) {
        const ssize_t n = ::write(fd, data, size);
        if (n < 0) { if (errno == EINTR) continue; return false; }
        if (n == 0) return false;
        data += n; size -= static_cast<std::size_t>(n);
    }
    return true;
}
}

DurableDictionaryStore::DurableDictionaryStore(DurableStoreLimits limits) : limits_(limits) {
    if (!limits_.max_file_bytes || !limits_.max_entries || !limits_.max_pending_messages ||
        !limits_.max_tokens_per_message || !limits_.max_string_bytes ||
        !limits_.max_active_requests || !limits_.max_ids_per_request)
        throw std::invalid_argument("durable store limits must be non-zero");
}

bool DurableDictionaryStore::save_atomic(const std::string& path, const DurableSnapshot& s,
                                         std::string* error) const {
    auto fail = [&](const char* why) { if (error) *error = why; return false; };
    if (path.empty() || s.context.session_id.empty() || s.context.namespace_id.empty() ||
        s.context.manifest_digest.empty()) return fail("path and dictionary context must not be empty");
    if (s.cached_entries.size() > limits_.max_entries ||
        s.pending_messages.size() > limits_.max_pending_messages ||
        s.active_requests.size() > limits_.max_active_requests) return fail("snapshot count limit exceeded");

    std::vector<std::uint8_t> data;
    data.insert(data.end(), std::begin(kMagic), std::end(kMagic));
    put_u32(data, kFormatVersion);
    put_string(data, s.context.session_id); put_string(data, s.context.namespace_id);
    put_u64(data, s.context.generation); put_string(data, s.context.manifest_digest);
    put_u32(data, static_cast<std::uint32_t>(s.cached_entries.size()));
    std::set<EntryId> entry_ids;
    for (const auto& e : s.cached_entries) {
        if (!entry_ids.insert(e.id).second || e.unit_type.empty() ||
            e.unit_type.size() > limits_.max_string_bytes || e.text.size() > limits_.max_string_bytes)
            return fail("invalid or duplicate cached entry");
        put_u64(data, e.id); put_string(data, e.unit_type); put_string(data, e.text);
    }
    put_u32(data, static_cast<std::uint32_t>(s.pending_messages.size()));
    std::set<MessageId> message_ids;
    for (const auto& m : s.pending_messages) {
        if (m.context != s.context || !message_ids.insert(m.id).second ||
            m.tokens.size() > limits_.max_tokens_per_message) return fail("invalid pending message");
        put_u64(data, m.id); put_u32(data, static_cast<std::uint32_t>(m.tokens.size()));
        for (const auto& t : m.tokens) {
            data.push_back(t.kind == Token::Kind::DictionaryReference ? 1 : 0);
            if (t.kind == Token::Kind::DictionaryReference) put_u64(data, t.entry_id);
            else {
                if (t.literal.size() > limits_.max_string_bytes) return fail("literal exceeds string limit");
                put_string(data, t.literal);
            }
        }
    }
    put_u32(data, static_cast<std::uint32_t>(s.active_requests.size()));
    std::set<RequestId> request_ids;
    std::set<EntryId> active_entry_ids;
    for (const auto& request : s.active_requests) {
        if (!request_ids.insert(request.request_id).second || request.unresolved_ids.empty() ||
            request.unresolved_ids.size() > limits_.max_ids_per_request)
            return fail("invalid durable request state");
        put_u64(data, request.request_id); put_u32(data, request.attempts);
        put_u64(data, request.remaining_timeout_ms);
        put_u32(data, static_cast<std::uint32_t>(request.unresolved_ids.size()));
        std::set<EntryId> local_ids;
        for (EntryId id : request.unresolved_ids) {
            if (!local_ids.insert(id).second || !active_entry_ids.insert(id).second)
                return fail("duplicate unresolved ID in durable requests");
            put_u64(data, id);
        }
    }
    if (data.size() + 4 > limits_.max_file_bytes) return fail("snapshot exceeds file-size limit");
    put_u32(data, crc32(data.data(), data.size()));

#ifndef _WIN32
    const std::string temp = path + ".tmp." + std::to_string(static_cast<unsigned long long>(::getpid()));
    int fd = ::open(temp.c_str(), O_WRONLY | O_CREAT | O_TRUNC, 0600);
    if (fd < 0) return fail("cannot create temporary snapshot file");
    bool ok = write_all(fd, data.data(), data.size()) && ::fsync(fd) == 0;
    const int saved_errno = errno;
    if (::close(fd) != 0) ok = false;
    if (!ok) { ::unlink(temp.c_str()); errno = saved_errno; return fail("cannot write or sync temporary snapshot"); }
    if (::rename(temp.c_str(), path.c_str()) != 0) { ::unlink(temp.c_str()); return fail("atomic snapshot rename failed"); }
    const auto slash = path.find_last_of('/');
    const std::string parent = slash == std::string::npos ? "." : (slash == 0 ? "/" : path.substr(0, slash));
    int dirfd = ::open(parent.c_str(), O_RDONLY | O_DIRECTORY);
    if (dirfd >= 0) { (void)::fsync(dirfd); ::close(dirfd); }
#else
    const std::string temp = path + ".tmp";
    { std::ofstream out(temp, std::ios::binary | std::ios::trunc);
      if (!out || !out.write(reinterpret_cast<const char*>(data.data()), static_cast<std::streamsize>(data.size())))
          return fail("cannot write temporary snapshot"); }
    if (std::rename(temp.c_str(), path.c_str()) != 0) return fail("atomic snapshot rename failed");
#endif
    return true;
}

bool DurableDictionaryStore::load(const std::string& path, DurableSnapshot* output,
                                  std::string* error) const {
    auto fail = [&](const char* why) { if (error) *error = why; return false; };
    if (!output || path.empty()) return fail("output and path are required");
    std::ifstream in(path, std::ios::binary | std::ios::ate);
    if (!in) return fail("cannot open snapshot");
    const auto end = in.tellg();
    if (end < 0 || static_cast<std::uint64_t>(end) > limits_.max_file_bytes || end < 16)
        return fail("snapshot size is invalid");
    std::vector<std::uint8_t> data(static_cast<std::size_t>(end));
    in.seekg(0);
    if (!in.read(reinterpret_cast<char*>(data.data()), static_cast<std::streamsize>(data.size())))
        return fail("cannot read snapshot");
    if (!std::equal(std::begin(kMagic), std::end(kMagic), data.begin())) return fail("snapshot magic mismatch");
    const std::size_t payload_end = data.size() - 4;
    // Read checksum using the same canonical big-endian representation.
    std::uint32_t stored_crc = 0;
    for (std::size_t i = payload_end; i < data.size(); ++i) stored_crc = (stored_crc << 8) | data[i];
    if (stored_crc != crc32(data.data(), payload_end)) return fail("snapshot checksum mismatch");

    // Parse through a bounded cursor using a small local offset reader.
    std::size_t p = 8;
    auto read32 = [&](std::uint32_t& v) { if (p + 4 > payload_end) return false; v=0; for(int i=0;i<4;++i)v=(v<<8)|data[p++]; return true; };
    auto read64 = [&](std::uint64_t& v) { if (p + 8 > payload_end) return false; v=0; for(int i=0;i<8;++i)v=(v<<8)|data[p++]; return true; };
    auto readstr = [&](std::string& v) { std::uint32_t n=0; if(!read32(n)||n>limits_.max_string_bytes||p+n>payload_end)return false; v.assign(reinterpret_cast<const char*>(data.data()+p),n);p+=n;return true; };
    std::uint32_t version=0; if(!read32(version)||version!=kFormatVersion)return fail("unsupported snapshot version");
    DurableSnapshot candidate;
    if(!readstr(candidate.context.session_id)||!readstr(candidate.context.namespace_id)||
       !read64(candidate.context.generation)||!readstr(candidate.context.manifest_digest) ||
       candidate.context.session_id.empty()||candidate.context.namespace_id.empty()||candidate.context.manifest_digest.empty())
        return fail("invalid snapshot context");
    std::uint32_t count=0; if(!read32(count)||count>limits_.max_entries)return fail("invalid cached-entry count");
    std::set<EntryId> entry_ids;
    for(std::uint32_t i=0;i<count;++i){ DictionaryEntry e; if(!read64(e.id)||!readstr(e.unit_type)||!readstr(e.text)||e.unit_type.empty()||!entry_ids.insert(e.id).second)return fail("invalid cached entry"); candidate.cached_entries.push_back(std::move(e)); }
    if(!read32(count)||count>limits_.max_pending_messages)return fail("invalid pending-message count");
    std::set<MessageId> message_ids;
    for(std::uint32_t i=0;i<count;++i){ ChatMessage m; std::uint32_t tokens=0; if(!read64(m.id)||!read32(tokens)||tokens>limits_.max_tokens_per_message||!message_ids.insert(m.id).second)return fail("invalid pending message header"); m.context=candidate.context;
        for(std::uint32_t j=0;j<tokens;++j){ if(p>=payload_end)return fail("truncated token"); const auto kind=data[p++]; Token t; if(kind==1){t.kind=Token::Kind::DictionaryReference;if(!read64(t.entry_id))return fail("truncated dictionary token");} else if(kind==0){t.kind=Token::Kind::Literal;if(!readstr(t.literal))return fail("truncated literal token");} else return fail("unknown token kind"); m.tokens.push_back(std::move(t)); }
        candidate.pending_messages.push_back(std::move(m)); }
    if(!read32(count)||count>limits_.max_active_requests)return fail("invalid active-request count");
    std::set<RequestId> request_ids; std::set<EntryId> active_entry_ids;
    for(std::uint32_t i=0;i<count;++i){ DurableRequestState request; std::uint32_t ids=0;
        if(!read64(request.request_id)||!read32(request.attempts)||!read64(request.remaining_timeout_ms)||
           !read32(ids)||ids==0||ids>limits_.max_ids_per_request||!request_ids.insert(request.request_id).second)
            return fail("invalid active-request record");
        std::set<EntryId> local;
        for(std::uint32_t j=0;j<ids;++j){ EntryId id=0; if(!read64(id)||!local.insert(id).second||!active_entry_ids.insert(id).second)return fail("invalid unresolved request ID"); request.unresolved_ids.push_back(id); }
        candidate.active_requests.push_back(std::move(request));
    }
    if(p!=payload_end)return fail("snapshot has trailing or malformed data");
    *output=std::move(candidate); return true;
}

} // namespace elf::chat
