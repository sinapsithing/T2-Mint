# Builder Manager
C++20 deterministic DAG planning library. Each wave contains independent modules.
Rejects missing, duplicate and cyclic dependencies. No shell execution or automatic clone.
Workspace manifest currently points to existing in-tree modules; external repository migration is not performed.
Build: cmake -S . -B build && cmake --build build && ctest --test-dir build --output-on-failure.
