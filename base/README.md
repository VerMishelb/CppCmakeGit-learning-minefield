# Project name
Ultra VGA Engine Mod Tool.
The forever unfinished CLI version rewrite that was supposed to be done ages ago.

# Building
## Windows
Requires CMake 4.2+.
2. Compile UVEMT
```
cmake -S . -B build -A Win32 -D simdutf_DIR="/simdutf"
cmake --build build --config Release -j
cmake --install build --config Release --prefix install
```
Alternatively, you can edit `configure.bat`, `build.bat` and `install.bat` with your values.
