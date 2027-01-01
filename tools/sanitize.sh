#!/usr/bin/env bash
# Copyright (c) 2026 Mikhail Grushinskiy

# Builds and runs the tests with one sanitizer. CI runs this for each of them.
#
#   tools/sanitize.sh address     Out of bounds, use after free, return or scope, leaks, bad iterators.
#   tools/sanitize.sh undefined   Undefined behavior: null and misaligned pointers, overflows, casts.
#   tools/sanitize.sh leak        Memory that nothing points to any more, at full speed.
#   tools/sanitize.sh thread      Data races between trees on different threads.
#   tools/sanitize.sh memory      Reads of memory that was never written.
#
# It needs Clang with its runtime libraries (libclang-rt-dev), and GCC for `address`.
# Builds go to build-sanitize/. Further arguments go to ctest.
set -euo pipefail

sanitizer=${1:?"Usage: $0 address|undefined|leak|thread|memory [ctest arguments]"}
shift
source=$(cd "$(dirname "$0")/.." && pwd)
root=${UWD_SANITIZE_DIR:-$source/build-sanitize}
build=$root/$sanitizer
options=(-DCMAKE_BUILD_TYPE=RelWithDebInfo -DUWD_WERROR=ON)
clang=(-DCMAKE_CXX_COMPILER="${CLANGXX:-clang++}")

# libc++ with the same instrumentation. Without it every string and vector would look unwritten.
build_libcxx() {
  local version prefix=$1
  version=$("${CLANGXX:-clang++}" -dumpversion)
  [[ -e $prefix/complete-$version ]] && return
  rm -rf "$prefix" "$root/llvm" "$root/llvm-build"
  git clone --quiet --depth 1 --branch "llvmorg-$version" --filter=blob:none --sparse \
    https://github.com/llvm/llvm-project "$root/llvm"
  git -C "$root/llvm" sparse-checkout set runtimes libcxx libcxxabi libunwind cmake llvm/cmake llvm/utils/llvm-lit
  cmake -S "$root/llvm/runtimes" -B "$root/llvm-build" -G Ninja -DCMAKE_BUILD_TYPE=Release \
    -DCMAKE_C_COMPILER="${CLANG:-clang}" "${clang[@]}" -DLLVM_USE_SANITIZER=MemoryWithOrigins \
    -DLLVM_ENABLE_RUNTIMES="libcxx;libcxxabi;libunwind" -DLIBCXX_INCLUDE_BENCHMARKS=OFF -DLIBCXX_INCLUDE_TESTS=OFF \
    -DLIBCXXABI_INCLUDE_TESTS=OFF -DLIBUNWIND_INCLUDE_TESTS=OFF -DCMAKE_INSTALL_PREFIX="$prefix"
  cmake --build "$root/llvm-build" --target install-cxx install-cxxabi install-unwind
  rm -rf "$root/llvm" "$root/llvm-build"
  touch "$prefix/complete-$version"
}

case $sanitizer in
  address)
    # With the checked containers of libstdc++, which also find iterators and references that a change made invalid.
    options+=(-DUWD_SANITIZE=address,undefined,pointer-compare,pointer-subtract -DCMAKE_CXX_FLAGS=-D_GLIBCXX_DEBUG)
    ;;
  undefined) options+=("${clang[@]}" -DUWD_SANITIZE=undefined,local-bounds,nullability) ;;
  leak | thread) options+=("${clang[@]}" -DUWD_SANITIZE="$sanitizer") ;;
  memory)
    libcxx=$root/libcxx
    mkdir -p "$root"
    build_libcxx "$libcxx"
    # SDL and the Vulkan drivers are not instrumented.
    options+=("${clang[@]}" -DUWD_SANITIZE=memory -DUWD_BUILD_VULKAN=OFF -DUWD_BUILD_SDL2=OFF
      -DCMAKE_CXX_FLAGS="-fsanitize=memory -fsanitize-memory-track-origins -nostdinc++ -isystem $libcxx/include/c++/v1"
      -DCMAKE_EXE_LINKER_FLAGS="-stdlib=libc++ -L$libcxx/lib -Wl,-rpath,$libcxx/lib -lc++abi")
    ;;
  *) echo "Unknown sanitizer: $sanitizer" >&2; exit 2 ;;
esac

export ASAN_OPTIONS=${ASAN_OPTIONS:-detect_stack_use_after_return=1:detect_invalid_pointer_pairs=2:strict_string_checks=1:check_initialization_order=1:strict_init_order=1}
export UBSAN_OPTIONS=${UBSAN_OPTIONS:-print_stacktrace=1}
export TSAN_OPTIONS=${TSAN_OPTIONS:-second_deadlock_stack=1}

cmake -S "$source" -B "$build" -G Ninja "${options[@]}"
cmake --build "$build"
ctest --test-dir "$build" --output-on-failure "$@"
