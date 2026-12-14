# QuickJS (quickjs-ng) — vendored for FeiLib's script engine. See SOURCE.md.
#
# Respect explicit toolsets such as -T v145. Default VS builds use clang-cl like FeiLib.
add_library(FeiQuickJS STATIC dtoa.c libregexp.c libunicode.c quickjs.c)

set_target_properties(FeiQuickJS PROPERTIES
    POSITION_INDEPENDENT_CODE ON
    C_STANDARD 11
    C_STANDARD_REQUIRED ON
    C_EXTENSIONS ON
)

if(UNIX)
    target_compile_options(FeiQuickJS PRIVATE -fvisibility=hidden)
endif()

target_include_directories(FeiQuickJS PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

target_compile_definitions(FeiQuickJS PRIVATE _GNU_SOURCE)
if(WIN32)
    target_compile_definitions(FeiQuickJS PRIVATE _WIN32_WINNT=0x0601)
endif()

if(MSVC AND (CMAKE_C_COMPILER_ID STREQUAL "Clang" OR (CMAKE_GENERATOR MATCHES "Visual Studio" AND NOT CMAKE_GENERATOR_TOOLSET)))
    # BigInt division needs the compiler-rt builtins for the target, not the host.
    if(CMAKE_C_COMPILER_ID STREQUAL "Clang")
        set(_qjs_clang "${CMAKE_C_COMPILER}")
    else()
        set_target_properties(FeiQuickJS PROPERTIES VS_PLATFORM_TOOLSET ClangCL)
        find_program(FEILIB_CLANG_CL NAMES clang-cl
            HINTS "${CMAKE_GENERATOR_INSTANCE}/VC/Tools/Llvm/x64/bin"
                  "${CMAKE_GENERATOR_INSTANCE}/VC/Tools/Llvm/bin"
            DOC "clang-cl for the Visual Studio QuickJS target")
        set(_qjs_clang "${FEILIB_CLANG_CL}")
    endif()
    if(NOT _qjs_clang)
        message(FATAL_ERROR "QuickJS-NG requires clang-cl. Install the Visual Studio LLVM tools or configure with clang-cl.")
    endif()

    set(_qjs_target)
    if(CMAKE_C_COMPILER_TARGET)
        set(_qjs_target "--target=${CMAKE_C_COMPILER_TARGET}")
    elseif(CMAKE_VS_PLATFORM_NAME STREQUAL "ARM64")
        set(_qjs_target --target=aarch64-pc-windows-msvc)
    elseif(CMAKE_VS_PLATFORM_NAME STREQUAL "Win32")
        set(_qjs_target --target=i686-pc-windows-msvc)
    elseif(CMAKE_VS_PLATFORM_NAME STREQUAL "x64")
        set(_qjs_target --target=x86_64-pc-windows-msvc)
    endif()
    execute_process(
        COMMAND "${_qjs_clang}" ${_qjs_target} /clang:--rtlib=compiler-rt /clang:--print-libgcc-file-name
        RESULT_VARIABLE _qjs_result OUTPUT_VARIABLE _qjs_runtime
        OUTPUT_STRIP_TRAILING_WHITESPACE ERROR_VARIABLE _qjs_error)
    file(TO_CMAKE_PATH "${_qjs_runtime}" _qjs_runtime)
    if(NOT _qjs_result EQUAL 0 OR NOT EXISTS "${_qjs_runtime}")
        message(FATAL_ERROR "Missing compiler-rt from ${_qjs_clang} ${_qjs_target}: ${_qjs_runtime} ${_qjs_error}")
    endif()
    message(STATUS "QuickJS compiler-rt: ${_qjs_runtime}")
    target_link_libraries(FeiQuickJS PUBLIC "${_qjs_runtime}")
endif()

if(MSVC)
    target_compile_options(FeiQuickJS PRIVATE
        /wd4018 /wd4100 /wd4200 /wd4244 /wd4267 /wd4389 /wd4996 /wd5045
    )
endif()

find_package(Threads REQUIRED)
target_link_libraries(FeiQuickJS PUBLIC Threads::Threads)
if(MINGW)
    target_link_libraries(FeiQuickJS PUBLIC winpthread)
endif()
if(UNIX)
    target_link_libraries(FeiQuickJS PUBLIC m)
endif()
