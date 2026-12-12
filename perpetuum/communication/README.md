# Communication Center: local registry prototype
C++20, bounded in-memory registry, monotonic heartbeat sequence and TTL.
Node identity is a label, not cryptographic authentication. Caller supplies trusted local clock and resource declarations.
No sockets, remote discovery, persistence, eviction, authorization or restart sequence recovery yet.
Build: cmake -S . -B build && cmake --build build && ctest --test-dir build --output-on-failure
Next: authenticated transport and durable node identity; no public listener before security review.
