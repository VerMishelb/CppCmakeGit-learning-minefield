/**
 * minidebug_config.h, 21.12.2026
 * Implements miniprint(f) on top of std::print (printf) that prints as "file.cpp:line, func(): {fmt}".
 * Copyright © 2025 VerMishelb <vermishelb535@gmail.com>.
 * Licensed under the WTFPL License. Do whatever you want with this.
 */

// Use #line macro to change the name of the current file.
// General usage examples are provided at the end.
// All useful functions are listed under #ifdef minidebug_DISABLE right above the examples.

/**
 * Options. Define before the first file inclusion if needed.
 */

// #define minidebug_DISABLE // Define this to replace all calls with nothing.
#define minidebug_miniprint_FILEptr stderr, // Please, keep the comma in `stdout,` unless this arg is empty.
// #define minidebug_miniprint_func std::print
#define minidebug_miniprintf_func fprintf
#define minidebug_colorise_output // If defined, escape sequences for colours will be used.
#if !defined(minidebug_output_prefix_val)
    #define minidebug_output_prefix_val "[mdbg] "
#endif
#define minidebug_output_prefix minidebug_COLOUR_PREFIX minidebug_output_prefix_val
#if !defined(minidebug_filepath_val)
    #define minidebug_filepath_val __FILE__ // Set to `__FILE__` or `""`, or something else entirely that evaluates into a string.
#endif
#define minidebug_filepath minidebug_COLOUR_FILE minidebug_filepath_val
#define minidebug_pretty_function_on_msvc // See line minidebug.h:23
#define minidebug_func_name __func__ // replace with __func__ if necessary. Used for printing.
