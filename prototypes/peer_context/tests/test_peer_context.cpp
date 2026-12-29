#include "elf/peer_context.hpp"
#include <cstdlib>
#include <iostream>
#include <string>

using namespace elf::security;
static void check(bool v, const char* m) { if (!v) { std::cerr << "FAIL: " << m << '\n'; std::exit(1); } }
static Observation obs(std::string id, ObservationKind k, std::string value,
                       ConsentBasis consent = ConsentBasis::NotRequired) {
    Observation o; o.id=std::move(id); o.kind=k; o.value=std::move(value);
    o.observed_at=100; o.expires_at=200; o.confidence=0.8; o.consent=consent; return o;
}
int main() {
    PeerContextStore store;
    const Scope peer{ScopeKind::Peer, "peer-A", ""};
    const Scope session{ScopeKind::Session, "peer-A", "session-1"};
    std::string error;
    check(store.add(peer, obs("ip-1", ObservationKind::IpEndpoint, "203.0.113.1"), &error), "add peer IP");
    check(!store.add(peer, obs("style-no-consent", ObservationKind::Style, "formal"), &error), "style needs consent");
    check(store.add(peer, obs("style-1", ObservationKind::Style, "formal", ConsentBasis::ExplicitOptIn), &error), "add consented style");
    auto verified_key = obs("key-1", ObservationKind::DeviceKey, "key-A");
    verified_key.provenance = Provenance::CryptographicallyVerified;
    check(store.add(session, verified_key, &error), "add session key");
    auto fake_verified_style = obs("bad-provenance", ObservationKind::Style, "formal", ConsentBasis::ExplicitOptIn);
    fake_verified_style.provenance = Provenance::CryptographicallyVerified;
    check(!store.add(peer, fake_verified_style, &error), "verified provenance only applies to device keys");

    auto a = store.assess(peer, {{ObservationKind::IpEndpoint,"198.51.100.2",Provenance::Observed,150}}, 150);
    check(a.severity == Severity::ReviewSuggested && !a.requires_step_up, "IP change is soft only");
    check(!a.prompt_lines.empty(), "soft deviation prompt exists");
    auto b = store.assess(session, {{ObservationKind::DeviceKey,"key-B",Provenance::CryptographicallyVerified,150}}, 150);
    check(b.severity == Severity::StrongReviewSuggested && b.requires_step_up, "device key change requires step-up");
    auto c = store.assess(peer, {{ObservationKind::DeviceKey,"key-B",Provenance::Observed,150}}, 150);
    check(c.deviations.empty(), "peer/session isolation");
    auto peer_key = obs("peer-key", ObservationKind::DeviceKey, "key-X");
    peer_key.provenance = Provenance::PeerAsserted;
    check(store.add(peer, peer_key, &error), "peer asserted device key can be retained as weak context");
    auto weak_key = store.assess(peer, {{ObservationKind::DeviceKey,"key-Y",Provenance::Observed,150}}, 150);
    check(!weak_key.requires_step_up, "unverified key change cannot require step-up");
    auto d = store.assess(peer, {{ObservationKind::Style,"casual",Provenance::Inferred,150}}, 150);
    check(d.severity == Severity::ReviewSuggested && !d.requires_step_up, "style is soft only");
    auto unknown = store.assess(Scope{ScopeKind::Peer,"unknown",""}, {}, 150);
    check(unknown.severity == Severity::Informational, "unknown profile is not suspicious");
    check(store.expire(200) == 4, "expiry removes records");
    check(store.observation_count(peer) == 0 && store.observation_count(session) == 0, "expired scopes removed");
    check(store.add(peer, obs("bad-scope", ObservationKind::IpEndpoint, "x"), &error), "re-add after expiry");
    check(!store.add(Scope{ScopeKind::Peer,"peer-A","session-1"}, obs("bad",ObservationKind::IpEndpoint,"x"), &error), "peer scope rejects session id");
    check(store.erase_scope(peer), "delete peer scope");
    std::cout << "peer_context_tests: all checks passed\n";
}
