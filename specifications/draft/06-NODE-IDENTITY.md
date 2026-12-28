# 06 — Node Identity (Draft)

**Status:** Public review draft. Not a finalized protocol.  
**Normative language:** “MUST”, “SHOULD”, and “MAY” express requirement strength within this draft only; they do not imply ratification.

## 1. Purpose

Define the identity concepts required to recognize an ELF node across changing networks, devices, and transports. This document deliberately does **not** select a cryptographic algorithm, key encoding, certificate format, or global naming authority.

The central rule is: **identity is not a network address**. An IP address, hostname, URL, port, QR code, or relay route is a locator or introduction mechanism. It MUST NOT, by itself, be treated as proof of node identity.

## 2. Terms

- **Participant:** a person, group, or other actor using or operating ELF.
- **Node:** a running ELF-capable agent with local state and one or more services.
- **Node identity:** a stable logical reference to a node, independent of its current endpoints.
- **Key material:** cryptographic material used by an identity profile to prove control or authorize actions.
- **Identity profile:** a replaceable, versioned definition of identity representation and proof mechanisms.
- **Locator:** information used to attempt contact, such as an endpoint, relay hint, LAN address, or removable-media reference.
- **Binding:** verifiable evidence associating a node identity with a key, descriptor, or service statement.
- **Recovery:** a process for restoring legitimate control after loss or compromise; it is not automatically equivalent to rotating a key.

## 3. Design requirements

1. A node identity MUST remain conceptually independent of endpoint changes.
2. A node MUST be able to publish multiple locators, and locators MUST be replaceable or expire without changing the identity.
3. Implementations MUST identify which identity profile and profile version they understand.
4. Identity proofs MUST be verified before an implementation treats an authenticated statement as coming from that identity.
5. A failed or unavailable identity service MUST NOT silently cause an implementation to accept an unverified replacement identity.
6. Implementations SHOULD support identity export, backup, and documented recovery procedures, subject to the chosen profile's security model.
7. Implementations SHOULD minimize stable identifiers exposed to parties that do not need them.
8. No single global registry or online authority is required by this draft.

## 4. Identity lifecycle

### 4.1 Creation

Creation produces a new identity instance under a selected identity profile. The implementation MUST communicate whether the identity is local-only, backed up, externally registered, or otherwise recoverable. It MUST NOT claim recoverability merely because a public identifier exists.

### 4.2 Verification

Verification checks that a presented proof satisfies the declared profile and is bound to the claimed identity. Verification result and trust decision are separate:

- **Proof result:** valid, invalid, unsupported, expired, or unavailable.
- **Trust decision:** accepted, rejected, quarantined, or requiring user/application policy.

A cryptographically valid proof does not automatically establish that the participant is trustworthy or that an action is authorized.

### 4.3 Rotation

Rotation replaces or supplements key material while preserving continuity of the logical identity, if and only if the selected profile provides a verifiable continuity mechanism. An implementation MUST NOT infer continuity from matching display names, endpoints, or user claims alone.

### 4.4 Revocation and compromise

A profile SHOULD define how compromised or retired key material is marked, how revocation evidence is distributed, and how offline verifiers behave when they cannot obtain fresh status. Implementations MUST expose freshness limitations rather than presenting stale status as current.

Revocation cannot be assumed to reach every offline node immediately. A receiver SHOULD apply locally configured risk policy when status is unknown or stale.

### 4.5 Recovery

Recovery mechanisms may include user-held recovery material, multiple authorized guardians, device-to-device transfer, or other profile-defined processes. Each mechanism introduces trust and coercion risks. Recovery MUST be explicit, auditable where practical, and distinguishable from ordinary login or endpoint discovery.

## 5. Identity and authorization are separate

Identity answers “which logical node or actor is making this statement?” Authorization answers “is this actor permitted to perform this operation on this object or service?”

A valid identity proof MUST NOT be interpreted as blanket permission. Authorization SHOULD be scoped to an object, operation, audience, and validity interval where applicable.

## 6. Threat model

Implementations and profiles MUST consider at least:

| Threat | Required consideration |
|---|---|
| Impersonation | An attacker claims another node's identity. Verify profile proofs and bindings. |
| Key theft | A legitimate identity's secret material is copied or extracted. Support rotation/revocation where the profile permits. |
| Replay | A previously valid proof or command is resent. Bind proofs to context, freshness, and/or unique operation identifiers. |
| Endpoint spoofing | An attacker advertises a victim's endpoint or substitutes a locator. Authenticate the identity independently of the locator. |
| Identity collision | Two unrelated nodes claim the same identifier. Define collision resistance and conflict handling in the profile. |
| Offline revocation lag | A node cannot learn that credentials were revoked. Expose status age and apply risk policy. |
| Linkability | Stable identifiers allow observers to correlate activity. Minimize unnecessary disclosure and support scoped/pseudonymous identities where feasible. |
| Recovery abuse | An attacker abuses recovery or guardian procedures. Make recovery policy explicit and protect against unauthorized takeover. |

This is a baseline, not a complete security assessment. Each concrete profile requires its own threat analysis.

## 7. Replaceable profile boundary

An identity profile is expected to define, at minimum:

- identity identifier syntax and canonical representation;
- key and proof formats, if used;
- proof creation and verification rules;
- binding and continuity evidence;
- rotation and revocation semantics;
- recovery model and limitations;
- privacy properties and metadata exposure;
- algorithm agility and profile-version migration.

The ELF core SHOULD depend on profile interfaces and stable semantics, not on one hard-coded key type. Profile negotiation MUST fail safely: unsupported profiles are reported as unsupported, not treated as valid by fallback.

## 8. Illustrative conceptual record (not a wire schema)

```text
NodeIdentityRecord {
    identity_profile: "<profile-name-and-version>"
    node_identifier: "<profile-defined-identifier>"
    proof_reference: "<optional-profile-defined-proof>"
    created_at: "<profile-defined-time-or-omitted>"
    recovery_capability: "<descriptive-status-only>"
}
```

This notation is explanatory pseudocode. It does not define field encoding, field order, signature algorithms, timestamps, or interoperability requirements.

## 9. Open decisions

- Which initial identity profile(s) should a reference implementation support?
- Should a node identity represent a device, a running installation, a service instance, or support multiple identity scopes?
- What continuity model is appropriate for key rotation?
- What recovery model is safe and usable for non-expert users?
- How should profiles express short-lived or audience-scoped identifiers?
- What minimum proof freshness can be required while preserving offline operation?

These questions remain open. Do not implement one answer as a universal ELF rule without a separately reviewed decision.

## 10. Conformance expectations

A conforming implementation of this draft's concepts can demonstrate that:

1. changing an endpoint does not change the logical identity;
2. a locator alone is never accepted as identity proof;
3. unsupported identity profiles are reported explicitly;
4. invalid, stale, and unavailable proof states are distinguishable;
5. identity verification does not silently grant authorization;
6. rotation, revocation, and recovery limitations are visible to the user or policy layer;
7. stable identity information is not disclosed beyond the configured need.

## 11. Relationship to other documents

This draft builds on `01-SYSTEM-MODEL.md`, `02-CORE-REQUIREMENTS.md`, and `04-OPEN-DECISIONS.md`. It informs node description and discovery, object authorship, message authentication, and secure peer connection work. It does not alter `MANIFESTO.md` or establish a final cryptographic protocol.
