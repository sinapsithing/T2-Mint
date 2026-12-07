# Development integration
Configure with cmake -S perpetuum -B build, build with cmake --build build, then run ctest --test-dir build --output-on-failure.
This aggregates module builds and existing tests, not runtime interoperability tests. No ISO is produced or published. Real guest boot, hardware validation, model inference, packaging and service integration remain open. AI is not a boot dependency.
