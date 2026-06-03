# Qt Asio Stream Client Simulator

A self-contained C++17 simulator for a high-concurrency AI streaming client. It mirrors the resume project architecture without requiring Qt or standalone Asio to be installed: UI-thread affinity, worker I/O threads, SSE-style frame parsing, bounded response cache, and request state management are implemented in portable standard C++.

## Why this repo exists

The resume mentions a Qt + Asio/Reactor client. This repository provides the complete local code artifact for that project while keeping the default build dependency-free. It can later be connected to real Qt widgets or Asio sockets because the core classes are separated from presentation code.

## Features

- `EventLoop`: Qt-like queued callbacks and thread-affinity event processing.
- `SseParser`: parses `event:`/`data:` Server-Sent Events frames.
- `StreamClient`: sends simulated async requests through worker threads and posts token updates back to the UI loop.
- `ResponseCache`: bounded LRU cache for conversation responses.
- Tests and an interactive console demo.

## Build on Windows

```powershell
cmd /c "call \"C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars64.bat\" && cl /std:c++17 /EHsc /O2 /Iinclude src\*.cpp tests\stream_client_tests.cpp /Fe:stream_client_tests.exe"
.\stream_client_tests.exe
cmd /c "call \"C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars64.bat\" && cl /std:c++17 /EHsc /O2 /Iinclude src\*.cpp examples\demo.cpp /Fe:stream_demo.exe"
.\stream_demo.exe
```
