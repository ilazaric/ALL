#!/usr/bin/env -S -i PATH=/bin:/usr/bin LC_ALL=C bash --noprofile --norc

set -euo pipefail

export HOME="$(getent passwd "$(id -u)" | cut -d: -f6)"
export XDG_RUNTIME_DIR="/run/user/$(id -u)"

SCRIPT_DIR="$(dirname "$(realpath "$0")")"
OBJ_DIR="$SCRIPT_DIR/objdir/gcc"
SRC_DIR="$SCRIPT_DIR/gcc"
PREFIX="/opt/GCC"

INSTALL=0
CLEAN_FIRST=0
ARG_ERRORS=0
CHECKING=yes
EXTEND_PATHS=1
USE_CCACHE=0
ADDED_SUFFIX=""
NO_BUILD=0
PURGE_OLD_INSTALL=0
TARGETS=""
LINKER=""
ADDED_CONFIG_OPTIONS=()
SANITIZE=0

function print_help() {
    echo './build-gcc.sh -- script to compile g++

options:
  -j NUM
    number of processes allowed to run in parallel, defaults to $(nproc)

  --targets <string>
    pass string to `make`, expands without quotes,
    so `--targets "foo bar"` makes sense

  --linker <string>
    passes to `--fuse-ld={}`

  --mold
    as-if `--linker mold`

  --sanitize
    enable address and undefined behaviour sanitizers

  --install
    run `make install` after successful build, fail if install already exists

  --reinstall
    run `make install` after successful build, but also remove old install if exists

  --no-build
    does not run `make`, terminates after configure

  --clean-first
    fully purge objdir before building

  --add-suffix <string>
    installs to /opt/GCC-<string>... instead of /opt/GCC

  --use-ccache
    wrap compilations with ccache
    (adds `/usr/lib/ccache` to `PATH`)

  --checking <string>
    argument for `--enable-checking=`
    default: yes
    description of `--enable-checking` from gcc/configure (`**` emph mine):
      --enable-checking[=LIST]
                          enable expensive run-time checks. With LIST, enable
                          only specific categories of checks. Categories are:
                          ** yes,no,all,none,release **. Flags are:
                          ** assert,df,extra,fold,gc,gcac,gimple,misc, **
                          ** rtlflag,rtl,runtime,tree,valgrind,types   **

  --dont-extend-paths-with-checking
    usually OBJ_DIR and PREFIX get extended with "-$CHECKING"
    this flag kills this extension
    only really relevant for CI

  --help
    print this message and exit
'
}

while [ "$#" -ne 0 ]
do
    OPTION="$1"
    shift
    case "$OPTION" in
        "-j")
            PARALLELISM="$1"
            shift
            ;;
        "--targets")
            TARGETS="$1"
            shift
            ;;
        "--mold")
            LINKER="mold"
            ;;
        "--sanitize")
            SANITIZE=1
            ;;
        "--linker")
            LINKER="$1"
            shift
            ;;
        "--add-suffix")
            ADDED_SUFFIX="$1"
            shift
            ;;
        "--install")
            INSTALL=1
            ;;
        "--reinstall")
            INSTALL=1
            PURGE_OLD_INSTALL=1
            ;;
        "--no-build")
            NO_BUILD=1
            ;;
        "--dont-extend-paths-with-checking")
            EXTEND_PATHS=0
            ;;
        "--clean-first")
            CLEAN_FIRST=1
            ;;
        "--use-ccache")
            USE_CCACHE=1
            ;;
        "--checking")
            CHECKING="$1"
            shift
            ;;
        "--help")
            print_help
            exit 0
            ;;
        *)
            echo "unknown argument: $OPTION"
            ARG_ERRORS=1
            ;;
    esac
done

if [ $ARG_ERRORS -eq 1 ]
then
    exit 1
fi

set -x

if [ "$ADDED_SUFFIX" != "" ]
then
    OBJ_DIR="$OBJ_DIR-$ADDED_SUFFIX"
    PREFIX="$PREFIX-$ADDED_SUFFIX"
fi

# life is easier when you have frame pointers.
# stacktraces dont need to touch dwarf.
# (obviously need dwarf if you care about symbol names though)
# tools like perf should be happy with it.
# fedora: https://fedoraproject.org/wiki/Changes/fno-omit-frame-pointer
# ubuntu: https://ubuntu.com/blog/ubuntu-performance-engineering-with-frame-pointers-by-default
FRAME_POINTER="-fno-omit-frame-pointer -mno-omit-leaf-frame-pointer"

COMMON_FLAGS="-O2 -g $FRAME_POINTER"

# if we want to mess with compilation flags,
# we probably dont want to do so for consumers of `*FLAGS_FOR_TARGET`.
# iirc asan build breaks otherwise.
BUILD_FLAGS="$COMMON_FLAGS"
TARGET_FLAGS="$COMMON_FLAGS"
if [ "$LINKER" != "" ]
then
    OBJ_DIR="$OBJ_DIR-$LINKER"
    BUILD_FLAGS="$BUILD_FLAGS -fuse-ld=$LINKER"
fi

if [ $EXTEND_PATHS -eq 1 ]
then
    OBJ_DIR="$OBJ_DIR-$CHECKING"
    PREFIX="$PREFIX-$CHECKING"
fi

if [ $USE_CCACHE -eq 1 ]
then
    export PATH="/usr/lib/ccache:$PATH"
    OBJ_DIR="$OBJ_DIR-ccache"
fi

if [ $SANITIZE -eq 1 ]
then
    OBJ_DIR="$OBJ_DIR-sanitize"
    BUILD_FLAGS="$BUILD_FLAGS -DUBSAN_BOOTSTRAP -fsanitize=address -fsanitize=undefined -fno-omit-frame-pointer"
    export ASAN_OPTIONS=detect_leaks=0:use_odr_indicator=1
fi

# TODO: might be able to go via TFLAGS instead
ADDED_CONFIG_OPTIONS+=(CFLAGS="$BUILD_FLAGS")
ADDED_CONFIG_OPTIONS+=(CXXFLAGS="$BUILD_FLAGS")
ADDED_CONFIG_OPTIONS+=(LDFLAGS="$BUILD_FLAGS")

ADDED_CONFIG_OPTIONS+=(CFLAGS_FOR_TARGET="$TARGET_FLAGS")
ADDED_CONFIG_OPTIONS+=(CXXFLAGS_FOR_TARGET="$TARGET_FLAGS")
ADDED_CONFIG_OPTIONS+=(LDFLAGS_FOR_TARGET="$TARGET_FLAGS")

set +x
echo
echo "general info:"
echo "OBJ_DIR              = $OBJ_DIR"
echo "PREFIX               = $PREFIX"
echo "CC                   = $(which gcc)"
echo "CXX                  = $(which g++)"
echo "ADDED_CONFIG_OPTIONS = ${ADDED_CONFIG_OPTIONS[@]}"
echo
set -x

if [ $CLEAN_FIRST -eq 1 ]
then
    echo "purging objdir ..."
    rm -rf "$OBJ_DIR"
fi

if [ -z ${PARALLELISM+x} ]
then
    PARALLELISM="$(nproc)"
    echo "defaulting parallelism to $PARALLELISM"
fi

cd "$SRC_DIR"
./contrib/download_prerequisites

if ! [ -d "$OBJ_DIR" ]
then
    mkdir -p "$OBJ_DIR"
    cd "$OBJ_DIR"
    "$SRC_DIR/configure"                 \
        --disable-multilib               \
        --prefix="$PREFIX"               \
        --enable-languages=c,c++         \
        --enable-frame-pointer           \
        --disable-libstdcxx-debug        \
        --enable-libstdcxx-backtrace     \
        --disable-bootstrap              \
        --disable-libvtv                 \
        --disable-libssp                 \
        --disable-libffi                 \
        --with-system-zlib               \
        --without-isl                    \
        --disable-libstdcxx-pch          \
        --disable-libgomp                \
        --disable-libquadmath            \
        --disable-nls                    \
        --enable-checking="$CHECKING"    \
        "${ADDED_CONFIG_OPTIONS[@]}"
else
    cd "$OBJ_DIR"
fi

# if [ $SANITIZE -eq 1 ]
# then
#     unset STAGE1_CFLAGS
#     unset STAGE1_CXXFLAGS
#     unset STAGE1_LDFLAGS
# fi

if [ $NO_BUILD -eq 1 ]
then
    echo "terminating without building ..."
    exit 0
fi

# export LD_PRELOAD=/lib/x86_64-linux-gnu/libasan.so.8

# file "/run/user/$(id -u)/bus"
# exit 1

# TODO: would be better to not unset it in first place
# DBUS_SESSION_BUS_ADDRESS="unix:path=/run/user/$(id -u)/bus" \
#   systemd-run --user --scope \
#   -p OOMPolicy=kill \


  choom -n 1000 -- \
  env -u DBUS_SESSION_BUS_ADDRESS -u INVOCATION_ID -- \
  make -j "$PARALLELISM" $TARGETS

if [ $PURGE_OLD_INSTALL -eq 1 ]
then
    echo "purging old install ..."
    rm -rf "$PREFIX"
fi

if [ $INSTALL -eq 1 ]
then
    echo "installing ..."
    if [ -e "$PREFIX" ]
    then
        echo "error, cannot install as directory already exists: $PREFIX"
        echo "note: consider using --reinstall"
        exit 1
    fi
    make install
fi
