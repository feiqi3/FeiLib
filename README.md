# FeiLib

A C++20 networking library with TCP, HTTP/1.1, HTTP/2, TLS, routing, async HTTP
requests, jobs, profiling, and optional QuickJS scripting. FeiLib is maintained
independently; BlogServer consumes a pinned version as a Git submodule.

## Build and test

```bash
git clone --recurse-submodules https://github.com/feiqi3/FeiLib.git
cd FeiLib
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release --parallel 2
ctest --test-dir build -C Release --output-on-failure
```

Requires CMake 3.16+, a C++20 compiler and OpenSSL development files. The tests
also require Python 3 and the `openssl` command. Use
`-DFEILIB_BUILD_TESTS=OFF` to build only the library. QuickJS is disabled by
default; `FEILIB_ENABLE_PROFILING` defaults to `ON`.

Linux and Windows are supported. The maintainer has confirmed Visual Studio
builds, including BlogServer's GitHub-hosted Windows CI environment. Specific
Visual Studio versions have not been pinned.

Enable optional QuickJS scripting with `-DFEILIB_ENABLE_SCRIPT=ON`. The split's
scripting-enabled builds were validated on Linux. BlogServer's existing Windows
CI leaves that option disabled by default; scripting-enabled Windows builds
require separate validation.

This repository's CI builds Linux with GCC (scripting enabled and disabled) and
Clang (scripting disabled), and builds Windows with the default Visual Studio
generator and scripting disabled.

For an existing checkout, initialize the exact dependency versions with
`git submodule update --init --recursive`. Third-party licenses remain in their
respective directories.

## Use from another CMake project

```cmake
add_subdirectory(external/FeiLib)
target_link_libraries(my_app PRIVATE FeiLib::FeiLib)
```

Public include paths and dependencies are supplied by the target. For example,
include `"FSocket.h"` or `"Http/FHttpServer.h"`. Build artifacts stay in the
build directory; no copy into the application's source tree is required.
On Windows, the target also supplies `NOMINMAX` and `WIN32_LEAN_AND_MEAN` to
consumers through its public CMake compile definitions.
Library tests are off by default when included in another project; set
`FEILIB_BUILD_TESTS=ON` and enable testing in the parent to include them.

Documentation: [async HTTP and jobs](docs/async-system.md),
[deferred HTTP](docs/deferred-http.md), [profiling](docs/profiling.md),
[scripting](docs/script-system.md), [script HTTP](docs/script-http.md).

The repository retains 172 commits extracted from the original BlogServer
`FeiLib/` history. Its initial standalone commit adds the third-party submodule
manifest and library tests previously maintained alongside BlogServer.

# Configurations available

## Logger    
LogShowLevel --- level for log to show   
LogSaveLevel --- level for log to save   
in following valuse:    
>   "trace" "debug" "info" "warn" "err" "critical" "off"

LogFile --- FileName to save log.
A valid path is acceptable   

LogFlushTime --- Time for log to be flushed    
in milliseconds.


## TCP Server    

SocketKeepAliveTime --- For socket option: SO_KEEPALIVE    
in seconds //may be    

TcpIdleTime --- For Tcp server to call OnIdleCallback     
in milliseconds.     

## SSL 
ALPNPreference --- To open http2 support.   
'http2' to enable http2 connection when it comes to alpn selection in ssl hand shake   

## Http Server   
HttpRequestWaitTime --- Time to wait for request transport finish.     
In Seconds.      

HttpConnectTimeout --- Time to wait for http connction time out.
In Seconds.        

Http2CloseImm --- Wether to close a http2 connection when connection survive time is larger than HttpRequestWaitTime, default is false, which will cause server to send GOAWAY frame first.  
"1" to enable          

Http2DrainTimeout --- Time to wait for closing connection after GOAWAY frame was sent.    
In Seconds.     


## Http2    
H2EnablePush --- To enable Http2 push promise.       
"1" to enable     

H2MaxStreamNum --- Max Stream can be processed in one http2 session.  
