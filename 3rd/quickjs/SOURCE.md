# QuickJS source

Core engine files from `https://github.com/quickjs-ng/quickjs`
(quickjs-ng, a community fork with native MSVC/Windows support), version
`0.18.0`.

The standalone CLI and OS bindings (`quickjs-libc`, `qjs`, `qjsc`, tests) are
not included. See `LICENSE`.

## Windows builds

The default Visual Studio build uses ClangCL for FeiLib and QuickJS.
CMake queries clang-cl for the target compiler-rt builtins used by BigInt.
Install the Visual Studio LLVM tools for this configuration.

To use native MSVC instead, configure a separate build directory with an
explicit toolset, for example `-G "Visual Studio 18 2026" -A x64 -T v145`
and `-DFEILIB_ENABLE_SCRIPT=ON`. The native build does not link compiler-rt.

## Local compatibility patch

In quickjs.c, JS_ThrowOutOfMemory clears the uncatchable flag on its own
exception so scripts can release buffers and recover under the same heap cap.
Interrupts remain uncatchable. Verify with Script.MemoryLimit and Script.BinaryHttp.
