#!/usr/bin/env bash

set -euo pipefail

function print_help() {
    echo './hijack.sh -- script to intercept program invocations

usage: ./hijack.sh [...options] -- [...binaries] -- [...command]

options:
  --output-dir PATH
    directory where it should write temporary and output files, defaults to $(mktemp -d)

  --clean-first
    remove contents of output dir

  --measure-time
    how long did it take to complete the sub-command?

  --measure-memory
    how much peak memory did the sub-command take?

  --help
    print this message and exit
'
}

OUTPUT_DIR=""
BINARIES=()
MEASURE_TIME=0
MEASURE_MEMORY=0
CLEAN_FIRST=0

while true
do
    OPTION="$1"
    shift
    case "$OPTION" in
        "--output-dir")
            OUTPUT_DIR="$(realpath -e "$1")"
            shift
            ;;
        "--clean-first")
            CLEAN_FIRST=1
            ;;
        "--measure-time")
            MEASURE_TIME=1
            ;;
        "--measure-memory")
            MEASURE_MEMORY=1
            ;;
        "--")
            break;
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

while true
do
    BINARY="$1"
    shift
    case "$BINARY" in
        "--")
            break;
            ;;
        *)
            # TODO: maybe `which "$BINARY"` ?
            # BINARIES+=("$(realpath -e "$BINARY")")
            BINARIES+=("$(which "$BINARY")")
            ;;
    esac
done

if [ "$OUTPUT_DIR" == "" ]
then
    OUTPUT_DIR="$(mktemp -d)"
fi

echo "OUTPUT_DIR     = $OUTPUT_DIR"
echo "BINARIES       = [${BINARIES[@]}]"
echo "MEASURE_TIME   = $MEASURE_TIME"
echo "MEASURE_MEMORY = $MEASURE_MEMORY"
echo "CLEAN_FIRST    = $CLEAN_FIRST"
echo

if ! [ -d "$OUTPUT_DIR" ]
then
    echo "ERROR: output dir is not a directory: $OUTPUT_DIR" > /dev/stderr
    exit 1
fi

if [ "$CLEAN_FIRST" -eq 1 ]
then
    echo "purging contents of output dir ..."
    find "$OUTPUT_DIR" -mindepth 1 -delete
    echo
fi

if ! [ "$(stat -c %h "$OUTPUT_DIR")" -eq 2 ]
then
    echo "ERROR: output dir is not empty: $OUTPUT_DIR" > /dev/stderr
    exit 1
fi

function write() {
    f="$OUTPUT_DIR/$1"
    shift
    printf "$@" >> "$f"
    echo >> "$f"
}

function h2() {
    write "hijack-2.sh" "$@"
}

# function h22() {
#     write "hijack-2-2.sh" "$@"
# }

function h3() {
    write "hijack-3.sh" "$@"
}

function preserve() {
    touch "$OUTPUT_DIR/regular_$1"
    h2 'mount --bind %q %q' "$(which "$1")" "$OUTPUT_DIR/regular_$1"
}

touch "$OUTPUT_DIR/hijack-2.sh"
h2 '#!/usr/bin/env bash'
h2 'set -euo pipefail'
# h2 'mount -t proc proc /proc'
# h2 'mount -t sysfs sysfs /sys'
# h2 'mount -t cgroup2 cgroup2 /sys/fs/cgroup'

preserve mount
preserve unshare
preserve bash
preserve mktemp
preserve env
[ "$MEASURE_TIME" -ne 1 ] || preserve date

mkdir "$OUTPUT_DIR/outputs"

touch "$OUTPUT_DIR/hijack-3.sh"
h3 '#!%q' "$OUTPUT_DIR/regular_bash"
h3 '%s' 'set -euo pipefail'
h3 'DIR="$(%q -d -p %q)"' "$OUTPUT_DIR/regular_mktemp" "$OUTPUT_DIR/outputs"
h3 '%s' 'printf "%q " "$@" > "$DIR/command"'
h3 '%s' 'echo >> "$DIR/command"'
h3 '%s' 'printf "%q\n" "$@" > "$DIR/command2"'
h3 '%s' 'BINARY="$1"; shift'

h3 'pwd > $DIR/pwd'

if [ "$MEASURE_TIME" -eq 1 ]
then
    h3 '%q %s' "$OUTPUT_DIR/regular_date" '-u +"%Y-%m-%d %H:%M:%S.%N" > "$DIR/timestart"'
    h3 '%q %s' "$OUTPUT_DIR/regular_date" '+%s%N > "$DIR/timestart2"'
fi

h3 '%q"$BINARY" "$@" && EC=$? || EC=$?' "$OUTPUT_DIR/normal_binaries"
# h3 'exec %q"$BINARY" "$@"' "$OUTPUT_DIR/normal_binaries"

if [ "$MEASURE_TIME" -eq 1 ]
then
    h3 '%q %s' "$OUTPUT_DIR/regular_date" '+%s%N > "$DIR/timeend2"'
    h3 '%q %s' "$OUTPUT_DIR/regular_date" '-u +"%Y-%m-%d %H:%M:%S.%N" > "$DIR/timeend"'
fi

h3 'echo "$EC" > "$DIR/exitcode"'
h3 'exit "$EC"'
chmod 0555 "$OUTPUT_DIR/hijack-3.sh"

mkdir "$OUTPUT_DIR/fake_binaries"
mkdir "$OUTPUT_DIR/normal_binaries"
for BINARY in "${BINARIES[@]}"
do
    mkdir -p "$OUTPUT_DIR/fake_binaries$(dirname "$BINARY")"
    touch "$OUTPUT_DIR/fake_binaries$BINARY"
    write "fake_binaries$BINARY" '#!%q' "$OUTPUT_DIR/regular_bash"
    write "fake_binaries$BINARY" 'set -euo pipefail'
    write "fake_binaries$BINARY" 'exec %q %q "$@"' "$OUTPUT_DIR/hijack-3.sh" "$BINARY"
    # write "fake_binaries$BINARY" 'exec %q "$@"' "$OUTPUT_DIR/normal_binaries$BINARY"
    chmod 0555 "$OUTPUT_DIR/fake_binaries$BINARY"
    mkdir -p "$OUTPUT_DIR/normal_binaries$(dirname "$BINARY")"
    touch "$OUTPUT_DIR/normal_binaries$BINARY"
    h2 '%q --bind %q %q' "$OUTPUT_DIR/regular_mount" "$BINARY" "$OUTPUT_DIR/normal_binaries$BINARY"
    h2 '%q --bind %q %q' "$OUTPUT_DIR/regular_mount" "$OUTPUT_DIR/fake_binaries$BINARY" "$BINARY"
    # ln -s "$OUTPUT_DIR/normal_binaries$BINARY" "$OUTPUT_DIR/fake_binaries$BINARY"
done

U="$(id -u)"
G="$(id -g)"
h2 'exec %q -U --map-user=%q --map-group=%q %q "$@"' "$OUTPUT_DIR/regular_unshare" "$U" "$G" "$OUTPUT_DIR/regular_env"
chmod 0555 "$OUTPUT_DIR/hijack-2.sh"

# # TODO: inline this
# touch "$OUTPUT_DIR/hijack-2-2.sh"
# h22 '#!%q' "$OUTPUT_DIR/regular_bash"
# h22 'set -euo pipefail'
# h22 'exec %q "$@"' "$OUTPUT_DIR/regular_env"
# chmod 0555 "$OUTPUT_DIR/hijack-2-2.sh"

# -UrmpniuCT --fork
unshare -Urm "$OUTPUT_DIR/hijack-2.sh" "$@"
