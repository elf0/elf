# Chat Peer and Session Security Context

**Status:** Working draft; additive design proposal. No wire format or production authentication implementation is frozen.

## 1. Purpose and scope

This specification adds optional password-based protection for a chat peer relationship or an individual chat session, and a privacy-preserving context record that can help a participant decide whether an unexpected peer interaction deserves additional verification.

The design separates three concerns:

1. **Authentication:** prove possession of an authorized credential or cryptographic key.
2. **Observed context:** record optional, time-bounded connection and device observations, with provenance and confidence.
3. **Conversation familiarity:** maintain user-controlled observations about communication style and habits, used only as weak risk signals or to phrase a verification prompt.

These concerns MUST NOT be collapsed into one score or treated as equivalent evidence. A familiar IP address, MAC address, location, writing style, or habit does not authenticate a peer.

## 2. Optional peer and session passwords

### 2.1 Scopes

A user MAY configure either or both of the following:

- **Peer password:** protects the relationship or peer profile. It applies to new sessions with that peer unless a policy explicitly exempts a session.
- **Session password:** protects one specific session. It is independent of other sessions with the same peer and MAY be required even when the peer relationship has no password.

No password is the default. A deployment MUST clearly show whether protection is disabled, required, or successfully established. An unauthenticated peer MUST NOT be silently upgraded to a trusted peer merely because a session password was entered.

### 2.2 Password protocol

A password MUST NOT be transmitted as plaintext, encrypted plaintext, a reusable hash, or a static password-derived verifier in an ordinary chat packet. Implementations SHOULD use a reviewed augmented password-authenticated key exchange (aPAKE/PAKE) protocol from a maintained cryptographic library. They MUST NOT invent a custom challenge-response construction.

The successful exchange establishes a cryptographic session secret. That secret MUST be domain-separated and bound to at least the protocol version, peer identities, session identifier, roles/directions, and handshake transcript. It MUST NOT be reused as a dictionary ID key, message nonce, or unrelated application key.

If the selected PAKE profile requires server-side password registration material, store only the protocol-defined hardened record, protect it as credential material, and apply access controls. Never store or log the raw password. A password change or removal MUST invalidate or rotate the relevant authentication state and MUST NOT silently rewrite old session history.

### 2.3 Lifecycle and failure behavior

- Password setup, replacement, removal, and recovery require explicit local user action.
- Password entry SHOULD be local to the endpoint and SHOULD use the platform's protected credential UI where available.
- Authentication attempts MUST be rate-limited with bounded backoff. Rate limits MUST avoid enabling trivial remote denial of service.
- Failure MUST reveal no password-dependent detail and MUST NOT fall back to anonymous access unless the user explicitly configured that policy.
- A forgotten password cannot be recovered from ELF. Recovery requires a separately configured recovery credential, trusted-device approval, or an explicit new relationship/session. Recovery MUST be visible and auditable.
- Peer and session passwords MUST be independent by default. Reusing the same password is discouraged; the UI SHOULD warn without collecting or comparing passwords across unrelated contexts.
- Password authentication does not replace device-key authentication, authorization, message AEAD, replay protection, or user confirmation for sensitive actions.

## 3. Peer context record

A peer context is a local, access-controlled record. It is not a public node descriptor and MUST NOT be automatically broadcast or copied to other peers.

A record SHOULD contain:

- stable local peer reference and the cryptographic identity/key fingerprints already verified;
- observation time, expiry, and source/provenance for every observation;
- last successful authenticated contact time;
- recent endpoint observations: IP address and address family, transport, and whether the address was directly observed or supplied by a relay;
- optional local-link MAC address, only when actually visible on the same link and collected with permission;
- optional device/install identifier or device-key fingerprint, distinguishing a cryptographic key from a self-asserted device label;
- optional location estimate, precision, source, and consent state;
- optional user-authored communication preferences and coarse style/habit summaries;
- confidence, freshness, and known limitations for each item.

The record MUST distinguish `observed`, `peer-asserted`, `locally-entered`, and `inferred` values. It MUST retain timestamps and expiry. A missing value is unknown, not evidence of suspiciousness.

## 4. Meaning and limits of metadata

### 4.1 IP address

An IP address is a temporary routing observation, not a person or device identity. Dynamic addressing, VPNs, proxies, carrier NAT, relay routing, and network changes are normal. A mismatch MUST NOT by itself trigger an accusation or permanent trust downgrade. Store only what is needed and expire stale endpoints.

### 4.2 MAC address

A MAC address is normally visible only on the local link. It is generally unavailable across routed networks and may be randomized, changed, spoofed, or hidden by a relay. Implementations MUST NOT claim to know a remote peer's MAC address when it was not directly observed. MAC addresses MUST NOT be used as a global peer identifier.

### 4.3 Location

Precise location collection MUST be opt-in and purpose-limited. Coarse location SHOULD be preferred. The record MUST identify whether location came from explicit device permission, a peer assertion, or a low-confidence network estimate. An IP-derived location MUST be labelled approximate and MUST NOT be treated as proof of physical presence. Location history MUST NOT be collected continuously by default.

### 4.4 Device

A device label, operating system string, user-agent-like field, or hardware description is self-asserted and spoofable. A device key fingerprint can support cryptographic continuity but does not prove who is holding the device. Device replacement and key rotation MUST have a visible re-verification path.

### 4.5 Style and habits

Style/habit data MAY include user-approved, coarse observations such as preferred language, typical response window, usual formality, common vocabulary, or established session conventions. It MUST NOT be used as biometric identification, a sole authentication factor, or a hidden behavioral fingerprint. Implementations MUST avoid silently deriving sensitive traits or retaining raw behavioral histories for this feature.

Style and habit observations are fallible and change over time. They MUST be editable, deletable, scoped to the local user's peer profile, and assigned a freshness/expiry policy. A peer may be travelling, ill, using assistive technology, translating, or communicating under stress; unusual behavior is not proof of impersonation.

## 5. Doubt and step-up verification

When the local user or a policy marks a peer interaction as doubtful, the system MAY construct a **verification prompt** from the available context. It MUST be framed as uncertainty, not a verdict. For example:

> This session differs from the peer's recent pattern: the device key is new and the endpoint changed. Verify through your previously trusted channel before sharing sensitive information.

Prompt rules:

1. Prefer concrete, explainable signals with provenance and timestamps.
2. Separate hard cryptographic failures from soft context deviations.
3. Never treat IP, MAC, location, device label, writing style, or habit mismatch alone as proof of fraud.
4. Do not reveal private profile details to the remote peer or an untrusted relay in the prompt.
5. Do not ask knowledge-based questions whose answers can be guessed from public or leaked personal information.
6. Prefer an out-of-band confirmation through a previously verified channel, or a pre-established high-entropy recovery/verification code kept by the user.
7. Let the user dismiss, annotate, or escalate the warning. Do not automatically block, report, or accuse a peer based only on soft signals.
8. Sensitive actions (credential changes, money transfer, key replacement, private-file release, or permission escalation) SHOULD require explicit step-up verification when risk is elevated.

A prompt generator SHOULD return structured reasons, confidence bands, evidence age, and recommended next action. It SHOULD avoid exposing a single opaque risk score. If evidence is insufficient, the prompt should say so.

## 6. Data minimization, consent, and retention

- Collection is off by default for precise location, local-link MAC, and behavioral observations.
- Collect only fields needed for a user-visible purpose; do not collect all available metadata merely because it exists.
- Peer context is private local data unless the user explicitly exports or shares a selected subset.
- Encrypt peer context at rest using a key protected by the platform or the user's local security boundary. Apply restrictive file permissions and exclude secrets from diagnostic logs.
- Define per-field retention and expiry. Provide a clear way to inspect, correct, export, and delete the local record.
- Do not retain continuous location trails or raw message histories solely to infer habits.
- Backups and durable snapshots MUST inherit the same confidentiality and deletion policy. The CRC-only prototype snapshot in specification 16 is not sufficient protection for peer-context secrets.
- Any synchronization of peer context MUST be explicit, end-to-end protected, field-scoped, and separately authorized. Default behavior is no synchronization.

## 7. Relationship to existing ELF security

Peer/session password authentication feeds into the authenticated session context described by the chat and encrypted-ID specifications. It does not alter dictionary ID semantics. Dictionary namespaces and generations remain session-bound. Password changes MUST NOT cause a receiver to decode old encrypted ID sequences under a new context.

The transport endpoint, node identity, participant identity, device identity, peer profile, and session identity remain distinct. A successful password exchange authenticates the configured peer/session credential; it does not independently establish a legal or real-world identity.

## 8. Suggested local data model

The following is conceptual and is not a wire-format commitment:

```text
PeerSecurityProfile
  peer_ref
  peer_auth_policy: disabled | optional | required
  protected_credential_record
  verified_device_keys[]
  context_observations[]
  communication_preferences
  retention_policy

SessionSecurityProfile
  session_id
  peer_ref
  session_auth_policy: disabled | optional | required
  protected_credential_record
  handshake_context
  created_at
  expires_at

ContextObservation
  kind: ip | mac | device | location | style | habit
  value_or_local_reference
  provenance: observed | peer_asserted | locally_entered | inferred
  observed_at
  expires_at
  confidence
  consent_basis

VerificationAssessment
  hard_failures[]
  soft_deviations[]
  evidence_age
  confidence_band
  recommended_action
```

Credential records and private values MUST NOT be serialized into ordinary chat messages. The eventual durable format must provide authenticated encryption and versioned migration before storing these records.

## 9. Requirements and acceptance tests

1. A peer can chat without a password when policy is disabled.
2. A peer password protects new sessions according to its configured policy.
3. A session password protects only its selected session and does not silently affect another session.
4. A password is never present in captured application packets, logs, crash reports, or dictionary entries.
5. Wrong-password attempts are bounded and do not disclose whether a peer profile exists.
6. A successful PAKE result is bound to the intended peer, session, roles, and transcript.
7. IP changes and absent MAC addresses do not independently authenticate or condemn a peer.
8. MAC collection is omitted when the remote MAC is not directly observable.
9. Location collection remains disabled without explicit permission; IP-derived location is marked approximate.
10. Device labels are distinguished from verified device keys.
11. Style/habit summaries are optional, editable, expiring, and never sole authentication factors.
12. A doubtful-peer prompt identifies evidence and uncertainty without exposing private profile data.
13. A user can verify through a previously trusted channel and dismiss or annotate a soft warning.
14. Deleting a peer context removes local observations according to the documented backup/retention policy.
15. Old dictionary snapshots cannot be restored into a different authenticated peer/session context.

## 10. Open decisions

Before implementation, choose the maintained PAKE profile and library, credential-record format, device-key enrollment/revocation UX, exact consent UX, per-field retention defaults, secure storage provider, and the prompt policy thresholds. Wire messages, cryptographic algorithms, and interoperable serialization remain intentionally unspecified here.


## 11. Reference prototype refinement (v0.11)

The C++17 prototype in `prototype/peer_context/` is local-only and in-memory. It keeps peer-wide and session-specific scopes separate; callers assess each scope explicitly rather than silently merging observations. Missing and expired observations are neutral. MAC, coarse location, style and habit observations require explicit opt-in or user entry.

The provenance enum includes `CryptographicallyVerified`. This is not a self-authenticating label: the caller may use it only after a real cryptographic device-key verification. A device-key change recommends step-up only when both the baseline and current key observations carry this provenance. A change can still be legitimate key rotation or device replacement; it is not proof of compromise. Other metadata changes remain soft deviations and can never independently require step-up.

This prototype does not implement PAKE, device enrollment, secure persistence, authenticated encryption, or key management. The existing CRC-protected durable dictionary snapshot is not suitable for storing peer-context secrets.
