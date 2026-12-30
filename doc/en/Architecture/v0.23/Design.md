# Design

The envelope contains schema, algorithm, key ID, opaque peer/session IDs, sender/recipient IDs, sequence, nonce and ciphertext. Canonical JSON is encrypted; routing and protocol metadata are bound as AES-GCM AAD. A fresh 96-bit random nonce is generated for each seal operation.

`ReplayGuard` accepts only `highest + 1`. Authentication and decoding happen before replay state advances. Gaps and reordering are rejected. Persist replay state atomically with application state.

The caller supplies a 32-byte key. Key ID is a selector, not identity proof. Sender/recipient labels do not independently authenticate identities; key distribution and authorization must do so. Ensure nonce uniqueness per AES-GCM key, preferably with directional keys. Peer/session IDs, routing labels, sequence, key ID and packet length remain visible. No metadata hiding, padding, forward secrecy or traffic-flow confidentiality is provided.
