#!/bin/sh
# Run from the repository root after building the CLI.
set -eu

cli="$PWD/bin/cross_class_cli"
help=$("$cli" --help)
test "$help" = "$("$cli" -h)"
test "$help" = "$("$cli")"

for line in "CrossClass $("$cli" --version)" "Executable: $cli" \
    "-h, --help" "-v, --version" "list-transpilers" \
    "<transpiler> <input-file> <output-file>"; do
    printf '%s\n' "$help" | grep -Fq -- "$line" || {
        echo "Help is missing: $line" >&2
        exit 1
    }
done
