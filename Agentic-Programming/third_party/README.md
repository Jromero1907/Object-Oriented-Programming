# Vendored Dependencies

These header-only dependencies are pinned for the Daily Focus Planner
application. They were obtained directly from their official GitHub
repositories. No system-wide installation is required.

## cpp-httplib

- Project: https://github.com/yhirose/cpp-httplib
- Pinned release: `v0.69.0`
- Header source: https://raw.githubusercontent.com/yhirose/cpp-httplib/v0.69.0/httplib.h
- License source: https://raw.githubusercontent.com/yhirose/cpp-httplib/v0.69.0/LICENSE
- Local header: `httplib.h`
- License: MIT; see `LICENSES/cpp-httplib-MIT.txt`
- SHA-256: `f2505ecaf6e3148a4dea8be7e4edb5caf47ddfc02cc9edd7c75adca91476d05e`

The project describes cpp-httplib as a single-file, header-only HTTP/HTTPS
library. The planner will use its HTTP server functionality without TLS and
will bind the server to `127.0.0.1`.

## nlohmann/json

- Project: https://github.com/nlohmann/json
- Pinned release: `v3.12.0`
- Header source: https://raw.githubusercontent.com/nlohmann/json/v3.12.0/single_include/nlohmann/json.hpp
- License source: https://raw.githubusercontent.com/nlohmann/json/v3.12.0/LICENSE.MIT
- Local header: `nlohmann/json.hpp`
- License: MIT; see `LICENSES/nlohmann-json-MIT.txt`
- SHA-256: `aaf127c04cb31c406e5b04a63f1ae89369fccde6d8fa7cdda1ed4f32dfc5de63`

The project provides a single-header JSON implementation with no separate
compiled library dependency.

## Verification

The headers were verified with Clang using C++17. The exact compile command
and result are recorded in the Milestone 1 handoff summary.
