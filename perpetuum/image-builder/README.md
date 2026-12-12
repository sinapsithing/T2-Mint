# DIOE Image Builder 0.1
Read-only source verification and workspace planning. Requires C++20, OpenSSL and nlohmann-json.
Usage: dioe-image plan SOURCE.iso EXPECTED_SHA256 EXISTING_EMPTY_WORKSPACE
Obtain the expected digest independently from a trusted upstream release. A digest match alone does not establish authenticity or bootability. Four times the source size is a preliminary space estimate, not a guarantee.
No extraction, mounts, package installation, image creation or bootloader changes are implemented.
