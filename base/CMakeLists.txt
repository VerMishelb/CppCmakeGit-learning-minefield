cmake_minimum_required(VERSION 4.0)

set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/$<CONFIG>")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/$<CONFIG>")

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED TRUE)
set(CMAKE_CXX_EXTENSIONS OFF)

project(base
    LANGUAGES C CXX 
    VERSION 0.0.0.1
    DESCRIPTION "Description"
    HOMEPAGE_URL "https://github.com/VerMishelb/CppCmakeGit-learning-minefield"
)

if (MSVC)
    add_compile_options("/utf-8")
endif()

add_executable(base)
target_include_directories(base PUBLIC src)
target_sources(base PRIVATE src/main.cpp)

#[[ Специально для msys
Во-первых, для MSYS+VS простого
export CC/CXX=C:\Program Files (x86)\Microsoft Visual Studio\18\BuildTools\VC\Tools\MSVC\14.51.36231\bin\Hostx64\x64\cl.exe
ему недостаточно, он падает с ошибкой. Нужно найти способ пнуть vcvars64 из msys.
%comspec% /k "C:\Program Files (x86)\Microsoft Visual Studio\18\BuildTools\VC\Auxiliary\Build\vcvars64.bat"


Во-вторых, без -static придётся докидывать libgcc_s_seh-1.dll, libstdc++-6.dll и libwinpthread-1.dll из /ucrt64/bin.
И если для первых двух есть -static-libgcc -static-libstdc++, то с pthreads неизвестно, что делать.
]]
target_link_libraries(base PRIVATE stdc++exp) # gcc не умеет print.

# target_link_options(base PRIVATE -static-libstdc++ -static-libgcc)
target_link_options(base PRIVATE -static)

# add_custom_command(TARGET base POST_BUILD
#     COMMAND "${CMAKE_COMMAND}" -E copy_if_different
#     $<TARGET_RUNTIME_DLLS:base>
#     $<TARGET_FILE_DIR:base>
#     COMMAND_EXPAND_LISTS
# )






#[[

CMake Error at C:/msys64/ucrt64/share/cmake/Modules/CMakeTestCXXCompiler.cmake:73 (message):
  The C++ compiler

    "C:/Program Files (x86)/Microsoft Visual Studio/18/BuildTools/VC/Tools/MSVC/14.51.36231/bin/Hostx64/x64/cl.exe"

  is not able to compile a simple test program.

  It fails with the following output:

    Change Dir: 'D:/dev/prj/CppCmakeGit-learning-minefield/base/build/CMakeFiles/CMakeScratch/TryCompile-5nvwra'

    Run Build Command(s): C:/msys64/ucrt64/bin/ninja.exe -v cmTC_2b625
    [1/2] C:\PROGRA~2\MICROS~3\18\BUILDT~1\VC\Tools\MSVC\1451~1.362\bin\Hostx64\x64\cl.exe  /nologo /TP -D_MBCS -DCMAKE_INTDIR=\"Debug\"  /DWIN32 /D_WINDOWS /EHsc  /Ob0 /Od -std:c++latest -MTd -RTC1 -Zi /showIncludes /FoCMakeFiles\cmTC_2b625.dir\Debug\testCXXCompiler.cxx.obj /FdCMakeFiles\cmTC_2b625.dir\Debug\ /FS -c D:\dev\prj\CppCmakeGit-learning-minefield\base\build\CMakeFiles\CMakeScratch\TryCompile-5nvwra\testCXXCompiler.cxx
    [2/2] C:\Windows\system32\cmd.exe /C "cd . && C:\msys64\ucrt64\bin\cmake.exe -E vs_link_exe --msvc-ver=1951 --intdir=CMakeFiles\cmTC_2b625.dir\Debug --rc=C:\msys64\ucrt64\bin\windres.exe --mt="" --manifests  -- C:\msys64\ucrt64\bin\ld.exe /nologo CMakeFiles\cmTC_2b625.dir\Debug\testCXXCompiler.cxx.obj  /out:Debug\cmTC_2b625.exe /implib:Debug\cmTC_2b625.lib /pdb:Debug\cmTC_2b625.pdb /version:0.0 /debug /INCREMENTAL /subsystem:console  kernel32.lib user32.lib gdi32.lib winspool.lib shell32.lib ole32.lib oleaut32.lib uuid.lib comdlg32.lib advapi32.lib && cd ."
    FAILED: [code=4294967295] Debug/cmTC_2b625.exe
    C:\Windows\system32\cmd.exe /C "cd . && C:\msys64\ucrt64\bin\cmake.exe -E vs_link_exe --msvc-ver=1951 --intdir=CMakeFiles\cmTC_2b625.dir\Debug --rc=C:\msys64\ucrt64\bin\windres.exe --mt="" --manifests  -- C:\msys64\ucrt64\bin\ld.exe /nologo CMakeFiles\cmTC_2b625.dir\Debug\testCXXCompiler.cxx.obj  /out:Debug\cmTC_2b625.exe /implib:Debug\cmTC_2b625.lib /pdb:Debug\cmTC_2b625.pdb /version:0.0 /debug /INCREMENTAL /subsystem:console  kernel32.lib user32.lib gdi32.lib winspool.lib shell32.lib ole32.lib oleaut32.lib uuid.lib comdlg32.lib advapi32.lib && cd ."
    RC Pass 1: command "C:\msys64\ucrt64\bin\windres.exe /fo CMakeFiles\cmTC_2b625.dir\Debug/manifest.res CMakeFiles\cmTC_2b625.dir\Debug/manifest.rc" failed (exit code 1) with the following output:
    Usage: C:\msys64\ucrt64\bin\windres.exe [option(s)] [input-file] [output-file]
     The options are:
      -i --input=<file>            Name input file
      -o --output=<file>           Name output file
      -J --input-format=<format>   Specify input format
      -O --output-format=<format>  Specify output format
      -F --target=<target>         Specify COFF target
         --preprocessor=<program>  Program to use to preprocess rc file
         --preprocessor-arg=<arg>  Additional preprocessor argument
      -I --include-dir=<dir>       Include directory when preprocessing rc file
      -D --define <sym>[=<val>]    Define SYM when preprocessing rc file
      -U --undefine <sym>          Undefine SYM when preprocessing rc file
      -v --verbose                 Verbose - tells you what it's doing
      -c --codepage=<codepage>     Specify default codepage
      -l --language=<val>          Set language when reading rc file
         --use-temp-file           Use a temporary file instead of popen to read
                                   the preprocessor output
         --no-use-temp-file        Use popen (default)
      -r                           Ignored for compatibility with rc
      @<file>                      Read options from <file>
      -h --help                    Print this help message
      -V --version                 Print version information
    FORMAT is one of rc, res, or coff, and is deduced from the file name
    extension if not specified.  A single file name is an input file.
    No input-file is stdin, default rc.  No output-file is stdout, default rc.
    C:\msys64\ucrt64\bin\windres.exe: supported targets: pe-x86-64 pei-x86-64 pe-bigobj-x86-64 elf64-x86-64 pe-i386 pe-bigobj-i386 pei-i386 elf32-i386 elf32-iamcu pdb elf64-little elf64-big elf32-little elf32-big srec symbolsrec verilog tekhex binary ihex plugin

]]