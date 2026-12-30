# Goal — ELF v0.24

Provide explicit key lifecycle metadata and crash-persistent replay protection for encrypted lazy dictionary synchronization.

The release must keep raw key material outside the project registry, preserve old key IDs for controlled decryption during rotation, and persist per-channel receive sequence state atomically. It does not claim to implement peer identity, key agreement, secure key storage, or forward secrecy.
