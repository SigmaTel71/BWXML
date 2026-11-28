BWXML-unboost
=====

A tool for unpacking BigWorld compressed data sections to plain XML.
Also supports packing XML back to its compressed form. Does not use Boost unlike the predecessor.

## How to build

Prerequisites are:
- [**args**](https://github.com/Taywee/args) argument parsing single-header header-only library by Taylor Richberger and Pavel Belikov
- [**Base64**](https://github.com/tobiaslocker/base64) encoding/decoding single-header header-only library by Tobias Locker
- [CMake](https://cmake.org/download/) 3.28 or newer
- [**pugixml**](https://github.com/zeux/pugixml) by Arseny Kapoulkine, tested and developed against v1.16.
- [Python](https://www.python.org/downloads/) 2.6.4 or newer for `bwxml-pyd` (Python binding for `libbwxml`)
- A sane C++17 conformant compiler
  - (optional) C++20 conformant compiler for the CLI utility. Its sanity is still a requirement.

Entries in bold are obtained by CMake during configuration process.

### Configuring

- `BUILD_BWXML_TOOL` (default: off)
  `bwxml` CLI tool target
- `BUILD_PYTHON_MODULE` (default: on)
  `bwxml-pyd` Python binding target, exported as `bwxml.pyd`

## Support

The libraries and tools are "tier 1" tested against the following systems and compilers:
- FreeBSD 15.2 `amd64` (Clang 21.1.8)
- Windows 11 Pro `amd64fre` (MSVC v145 provided by Visual Studio 2026 aka Visual Studio "18")

Feel free to post on the official EI Forums [topic](https://forum.k2mg.net/?showtopic=2737) or use [issues](https://github.com/SigmaTel71/BWXML/issues) to report a bug. **These are the only communication ways we can provide.**
