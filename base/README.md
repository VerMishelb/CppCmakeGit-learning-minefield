# Project name
Project description

# Building
## Windows
Requires CMake 4.2+.
1. Execute one after another:
```sh
cmake -S . -B build -A Win32
cmake --build build --config Release -j
cmake --install build --config Release --prefix install
```
Alternatively, you can edit (or peek into) `configure.bat`, `build.bat` and `install.bat` with your values.

# Build options
Set with `-D` when configuring with CMake (`cmake -S . -B build -D OPTION=VALUE`).

|Option|Values|Description|
|-|-|-|
|CMAKE_BUILD_TYPE|Release<br>Debug<br>RelWithDebInfo<br>MinSizeRel|CMake variable. See [this page](https://cmake.org/cmake/help/latest/variable/CMAKE_BUILD_TYPE.html).<br>For Ninja Multi-Config and Visual Studio generators use `--config` build option instead.|
|BUILD_SHARED_LIBS|ON<br><ins>OFF</ins>|CMake variable. Build DLL (.so) instead of LIB (.a).|
|OPT_STATIC_MSVCRT|<ins>ON</ins><br>OFF|Use static Visual C++ Runtime library.|
