# Savage Wind on an Intel or AMD Mac (x86-64)

Status: the program and the game code (1.9.0) build, link and pass the processor tests below, and the game starts up to
the point where it needs a window. It has not been run on a graphics card yet. Upstream supports Apple Silicon only ([macos.md](macos.md)); this is the fork's own work.

## Building

With SDL3 and FFmpeg in one prefix and a Vulkan SDK (loader, headers, `libshaderc_shared`) in another, both already on
the Mac:

    tools/link_deps_macos.sh <prefix with SDL3 and FFmpeg> /usr/local
    make -j$(sysctl -n hw.ncpu) DEPS=$PWD/build/deps-x86_64

`DEPS` must be an absolute path: the program looks for the libraries there. The script only makes links. Without `DEPS`
the Makefile takes Homebrew's `/usr/local`. `make gen` needs `tools/venv` with `lz4`, `capstone` and `unicorn`.

## Game files

`SAVAGEWIND_DATA_ROOT` keeps the game files, saves and caches in a folder of their own, outside the checkout. With it the
program doesn't pick the system's compiler by itself:

    export SAVAGEWIND_DATA_ROOT=<folder> SAVAGEWIND_CC=/usr/bin/clang
    build/savagewind settings set precompile_shaders 0
    SAVAGEWIND_PRECOMPILE_NO_PIPELINES=1 build/savagewind setup <file.nup>

The last two keep the setup off the graphics card, which it otherwise opens before it looks at the files.

## What differs from Apple Silicon

- **Game code:** portable C with `-march=x86-64-v3`, as on Windows and Linux, not the guest's own instructions.
- **Crash reports:** x86-64 has no link register, so the return address comes from the top of the stack.
- **Threads:** 16 MB of stack instead of macOS's 512 KB (`runtime/platform/macos_compat.h`), on every Mac: a driver such
  as Mesa's NVK compiles shaders on the thread that asks for a pipeline.
- **Driver:** what the renderer does only for MoltenVK follows the driver, not the system. With another one, chosen for
  this process with `VK_DRIVER_FILES`, FSR 3 frame generation is offered too.

## Tests

    python3 tools/test_simd.py --cflags=-march=x86-64-v3    # and with --locals, and with --fpnative
    make DEPS=$PWD/build/deps-x86_64 test-macos-thread-stack
    python3 tools/test_lift.py <exefs>/main 0x7000000000 6000    # and with --locals; needs your own game files

Some `make test-*` targets are written for Linux's linker and system calls and do not build on a Mac.
