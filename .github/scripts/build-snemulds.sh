#!/usr/bin/env bash
# Builds SNEmulDS.nds / SNEmulDS.srl from scratch on a disposable Ubuntu x86_64 machine.
# WARNING: installs the TGDS toolchain into /usr/arm-none-eabi (meant for CI runners).
set -euo pipefail

REPO="$(cd "$(dirname "$0")/../.." && pwd)"
WORK="${WORK:-$(mktemp -d)}"
LOGS="${LOGS:-$WORK/logs}"
mkdir -p "$WORK" "$LOGS"
SUDO=""; [ "$(id -u)" -eq 0 ] || SUDO="sudo"

# Pinned TGDS 1.65 sources
NEWLIB_SHA=fcc9fe4d0eaad2d722d97d92501743d23668394d
PACKAGES_SHA=c5a55aeeb585ac08b8d2d23d89657be90c32b58b
UTILS_SHA=dabf8a19e7749c238327e8da32a7c9994c92004c
SDK_SHA=cd512a099c8e19ac4c9a836b706ad634be35d8b9

export TGDS_ENV=linux
export DEFAULT_GCC_PATH=/usr/arm-none-eabi/lib/newlib-nano-2.1-nds/6.2_2016q4/
TOOLBIN=/usr/arm-none-eabi/bin
TGDSLIB=${DEFAULT_GCC_PATH}arm-eabi/lib/newlib-nano-2.1-nds

fetch() { # name sha dir
	[ -d "$3/.git" ] && return 0
	git init -q "$3"
	git -C "$3" fetch -q --depth 1 "https://github.com/cotodevel/$1" "$2"
	git -C "$3" checkout -q FETCH_HEAD
}

# The upstream Makefiles ignore many errors, so every step checks its output
need() { for f in "$@"; do [ -s "$f" ] || { echo "ERROR: missing build output: $f" >&2; exit 1; }; done; }

run() { # logname command...
	local log="$LOGS/$1.log"; shift
	echo "== $(basename "$log" .log)"
	"$@" > "$log" 2>&1 || { tail -n 80 "$log"; exit 1; }
}

fetch newlib-nds "$NEWLIB_SHA" "$WORK/newlib-nds"
fetch packages "$PACKAGES_SHA" "$WORK/packages"
fetch toolchaingenericds-utils "$UTILS_SHA" "$WORK/utils"
fetch toolchaingenericds "$SDK_SHA" "$WORK/toolchaingenericds"

echo "== prebuilt GCC 4.9 arm-eabi"
mkdir -p "$WORK/ex"
tar xf "$WORK/packages/newlib-nds-packages/newlib-nds-packages.tar.xz" -C "$WORK/ex"
$SUDO mkdir -p /usr/arm-none-eabi
$SUDO chown -R "$(id -u):$(id -g)" /usr/arm-none-eabi
cp -a "$WORK/ex/newlib-nds-packages/tgds-xubuntu-18.04/gcc-arm-none-eabi-4_9-2015q3/." /usr/arm-none-eabi/
chmod -R u+rwX,a+rX /usr/arm-none-eabi
need "$TOOLBIN/arm-eabi-gcc"

echo "== TGDS headers, linker scripts and makefiles"
SHARED="$WORK/newlib-nds/installer/shared"
mkdir -p "$DEFAULT_GCC_PATH"
cp -r "$SHARED/6.2_2016q4/." "$DEFAULT_GCC_PATH"
[ -f "${DEFAULT_GCC_PATH}Makefile.basenewlib" ] || cp "$SHARED/Makefile.basenewlib" "$DEFAULT_GCC_PATH"
mkdir -p "$TGDSLIB"
cp -r "$WORK/newlib-nds/newlib-src/newlib/libc/include" "$TGDSLIB/"
cp -r "$WORK/newlib-nds/newlib-nds/newlib-nds-headers" "$TGDSLIB/"
cp -r "$WORK/newlib-nds/newlib-nds/linkers" "$TGDSLIB/"
cp -r "$WORK/newlib-nds/newlib-nds/TGDSMakefiles" "$TGDSLIB/"

echo "== host tools (ndstool, toolchaingenericds-utils)"
7z x -y "$WORK/newlib-nds/newlib-nds/misc/ndstool-lat.zip" -o"$WORK/ndstool" > "$LOGS/ndstool-unzip.log"
run ndstool-configure make -C "$WORK/ndstool/Coto88-ndstool-fa6b6d018813"
run ndstool make -C "$WORK/ndstool/Coto88-ndstool-fa6b6d018813"
cp "$WORK/ndstool/Coto88-ndstool-fa6b6d018813/ndstool" "$TOOLBIN/"
run utils make -C "$WORK/utils"
need "$TOOLBIN/ndstool" "$TOOLBIN/toolchaingenericds-utils"

# Must go through the top level Makefile (it exports the variables the sub-makes use).
# Its default target also runs apt-get and reinstalls everything, so only build the libs.
printf 'ci-libs:\n\t$(MAKE) -R -C arm7\n\t$(MAKE) -R -C arm9\n' > "$WORK/ci-libs.mk"
run newlib make -C "$WORK/newlib-nds/newlib-nds" -f Makefile -f "$WORK/ci-libs.mk" ci-libs
need "$TGDSLIB/libcnano7.a" "$TGDSLIB/libcnano9.a"

run tgds-sdk make -C "$WORK/toolchaingenericds"

# The repo ships old binaries: remove them so a failed build can't pass as a good one
rm -f "$REPO/release/arm7dldi-ntr/SNEmulDS.nds" "$REPO/release/arm7dldi-twl/SNEmulDS.srl"
run snemulds make -C "$REPO"
need "$REPO/release/arm7dldi-ntr/SNEmulDS.nds" "$REPO/release/arm7dldi-twl/SNEmulDS.srl"
echo "BUILD OK"
