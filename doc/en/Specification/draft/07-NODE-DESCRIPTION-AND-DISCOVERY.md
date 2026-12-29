# 07 — Node Description and Discovery (Draft)

**Status:** Public review draft. Not a finalized protocol.  
**Scope:** Describing a node and finding possible peers or services. This document does not make a discovered node trusted.

## 1. Purpose

Define a transport-independent model for publishing node capabilities and contact hints, and for discovering candidate nodes. It develops the repository's early `node.elf` and `/node` ideas without making HTTP or HTTPS mandatory to ELF.

Discovery answers “how can I learn about a candidate?” Authentication answers “who controls the identity behind this statement?” Authorization answers “may this peer perform this operation?” These are separate steps.

## 2. Concepts

- **Node descriptor:** a bounded, versioned description of a node and its advertised capabilities.
- **Endpoint:** a transport-specific contact address.
- **Locator:** a hint that may help reach a node, including an endpoint, relay, LAN hint, or out-of-band reference.
- **Service descriptor:** a description of one service, its interface/version, and relevant capability claims.
- **Discovery source:** a mechanism or source from which candidate descriptors are obtained.
- **Freshness:** evidence about how recently a descriptor or its bindings were issued or refreshed.
- **Candidate peer:** a discovered node that has not necessarily been authenticated or trusted.

## 3. Node descriptor requirements

A descriptor format SHOULD be able to express:

- descriptor format identifier and version;
- claimed node identity and identity profile/version;
- one or more endpoints or other locators, each with a transport/protocol label;
- supported protocol versions and optional feature identifiers;
- advertised services and their interface versions;
- capability statements with explicit scope;
- issue time and optional expiry/freshness metadata;
- integrity/authenticity binding according to the identity profile;
- optional human-readable label, clearly treated as untrusted display metadata.

A descriptor MUST NOT treat an IP address, DNS name, URL, or display label as the node identity. A descriptor MUST NOT imply that an advertised capability has been independently verified.

## 4. Descriptor trust and processing

Descriptors are untrusted input until their structure, bounds, and identity binding have been checked.

Implementations MUST:

1. enforce size, nesting, string-length, and collection-count limits before expensive processing;
2. reject malformed encodings and ambiguous duplicate fields according to the selected format;
3. validate descriptor version and report unsupported versions;
4. verify the claimed identity binding before treating signed claims as authenticated;
5. keep authenticated claims distinct from unverified labels and observations;
6. apply endpoint policy before connecting;
7. avoid automatic downgrade to weaker protocol versions without explicit policy;
8. avoid treating descriptor retrieval over HTTPS as proof of the node's ELF identity.

### 4.1 SSRF and endpoint safety

A discovery implementation that fetches URLs or connects to advertised endpoints can become a network pivot. It SHOULD apply destination restrictions and MUST defend against at least:

- loopback, link-local, private, multicast, and reserved address abuse where such destinations are not explicitly permitted by policy;
- DNS rebinding and hostname changes between validation and connection;
- redirects to disallowed destinations;
- URL user-info, confusing schemes, malformed ports, and parser disagreement;
- oversized responses, decompression bombs, and excessive redirect chains;
- unexpected protocols or ports;
- endpoint substitution between validation and use.

Private/LAN endpoints are legitimate in many local-first deployments; restrictions must therefore be policy-aware rather than blindly banning all private addresses. User-approved local discovery can be allowed with clear scope.

## 5. Discovery methods

No single discovery method is mandatory. Implementations may combine:

1. **Configured bootstrap peers:** user- or administrator-configured starting points. A bootstrap peer is a source of candidates, not a global authority.
2. **Cached peers:** previously encountered descriptors, subject to freshness and revocation checks.
3. **Local network discovery:** optional multicast, broadcast, or other LAN mechanisms. Must be scoped to the local network and avoid leaking identifiers unnecessarily.
4. **Manual exchange:** copy/paste, QR code, or a short invitation string. The invitation is a locator or introduction token, not automatically an identity proof.
5. **Removable media:** exchange descriptors or bundles across disconnected environments. Imported data remains untrusted until verified.
6. **HTTP-based discovery:** a node may expose a descriptor such as `node.elf` or a `/node` resource. HTTP/HTTPS is one possible profile, not a required core transport.
7. **Application-mediated introductions:** an existing trusted contact or service may introduce candidates, but the introduction does not replace end-to-end identity verification.

## 6. Service discovery

A node may advertise multiple services. Each service statement SHOULD include:

- stable service type identifier and version;
- interface/protocol version;
- locator(s) or a rule for deriving them from the node descriptor;
- capability scope and relevant access requirements;
- whether the service is local-only, peer-accessible, or publicly advertised;
- freshness/expiry information.

A service statement MUST be bound to the node identity or explicitly marked as an unverified third-party observation. A client MUST NOT infer that every advertised service is enabled, reachable, safe, or authorized for the client.

## 7. Freshness, expiry, and cache behavior

Descriptors may become stale when endpoints, keys, services, or capabilities change. Implementations SHOULD support expiry or refresh hints and SHOULD record when a descriptor was observed.

A descriptor without expiry is not necessarily permanent. Implementations MUST NOT silently present old cached endpoints as confirmed current endpoints. They SHOULD distinguish at least: fresh, stale, expired, and unknown freshness.

Offline operation may prevent refresh. The user or policy layer should be able to decide whether to attempt a stale locator, request confirmation, or defer connection.

## 8. Privacy considerations

Discovery can reveal presence, network topology, interests, service usage, and stable identifiers. Implementations SHOULD:

- make broad/public advertisement opt-in where feasible;
- scope LAN discovery to the local network;
- avoid broadcasting stable identity material when a less identifying introduction is sufficient;
- allow users to disable discovery methods independently;
- minimize retention of observed peer metadata;
- make relay/bootstrap dependencies visible;
- avoid treating public reachability as a default requirement.

## 9. Illustrative descriptor (not a wire schema)

```text
NodeDescriptor {
    format: "<descriptor-format>/<version>"
    identity: {
        profile: "<identity-profile>/<version>"
        identifier: "<profile-defined-id>"
        binding: "<profile-defined-proof>"
    }
    locators: [
        { transport: "<transport-id>", address: "<endpoint-or-hint>" }
    ]
    protocols: ["<protocol-id>/<version>"]
    services: [
        { type: "<service-id>", version: "<interface-version>", scope: "<scope>" }
    ]
    issued: "<format-defined-value>"
    expires: "<optional-format-defined-value>"
}
```

This is conceptual pseudocode only. It does not define JSON, CBOR, binary encoding, URL semantics, cryptographic signatures, or canonical serialization.

## 10. Relationship to the original HTTP notes

The existing `design/http.txt` proposes a web root containing `node.elf`, a `/node` resource, and file/map endpoints. This draft preserves the useful idea that an ordinary HTTP server can participate as an ELF node or expose a node description. It does not ratify those path names or endpoint semantics. File and map APIs require their own specifications, authorization model, and compatibility rules.

## 11. Open decisions

- What descriptor serialization format should the first interoperable profile use?
- Which fields are mandatory for a minimal descriptor?
- How are endpoints represented for each transport?
- What expiry defaults and clock assumptions are acceptable?
- How should LAN discovery avoid identity leakage and spoofing?
- Should HTTP discovery use a well-known path, `node.elf`, or both?
- How are service capabilities and authorization requirements represented?
- Which SSRF protections are mandatory in each implementation environment?

No answer is finalized here.

## 12. Conformance expectations

A conforming implementation of these concepts can demonstrate that:

1. it can parse a bounded descriptor and reject malformed or oversized input;
2. it distinguishes candidate discovery from authentication and trust;
3. it binds authenticated descriptor claims to a node identity profile;
4. it treats locators as mutable, untrusted contact hints;
5. it reports stale/expired/unknown freshness distinctly;
6. it applies endpoint safety policy before outbound connections;
7. it does not require HTTP, a global registry, or a single bootstrap operator;
8. it can disable or scope discovery methods to reduce privacy exposure.

## 13. Relationship to other documents

Read with `01-SYSTEM-MODEL.md`, `02-CORE-REQUIREMENTS.md`, and `06-NODE-IDENTITY.md`. This draft informs peer connection, service advertisement, and future transport profiles. It does not modify `MANIFESTO.md`.
