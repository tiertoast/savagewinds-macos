#!/bin/sh
# Makes a DEPS prefix of symlinks to libraries that are already on this Mac, for a build without Homebrew and without
# downloads (docs/macos-x86_64.md):
#   tools/link_deps_macos.sh <prefix with SDL3 and FFmpeg> [<Vulkan SDK prefix, /usr/local>] [<output, build/deps-x86_64>]
#   make DEPS=build/deps-x86_64
# Two prefixes, since the first one's Vulkan headers may be too old for the renderer: only the second's are linked.
set -eu
[ $# -ge 1 ] || { sed -n '2,6s/^# \{0,1\}//p' "$0"; exit 2; }
cd "$(dirname "$0")/.."
media=$1 vulkan=${2:-/usr/local} out=${3:-build/deps-x86_64}
need() { [ -e "$1" ] || { echo "not found: $1" >&2; exit 1; }; }
rm -rf "$out/include" "$out/lib"
mkdir -p "$out/include" "$out/lib"
out=$(cd "$out" && pwd)
for d in SDL3 libavcodec libavformat libavutil libswscale; do
    need "$media/include/$d"; ln -s "$media/include/$d" "$out/include/$d"
done
for d in vulkan vk_video shaderc; do need "$vulkan/include/$d"; ln -s "$vulkan/include/$d" "$out/include/$d"; done
for l in SDL3 avcodec avformat avutil swscale; do
    need "$media/lib/lib$l.dylib"
    for f in "$media/lib/lib$l".*dylib; do ln -s "$f" "$out/lib/${f##*/}"; done
done
for l in vulkan shaderc_shared; do
    need "$vulkan/lib/lib$l.dylib"
    for f in "$vulkan/lib/lib$l".*dylib; do ln -s "$f" "$out/lib/${f##*/}"; done
done
grep 'define VK_HEADER_VERSION ' "$out/include/vulkan/vulkan_core.h"
echo "$out"
