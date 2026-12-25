#!/usr/bin/env bash
# Compile all sketches in the given week folders. GitHub Actions uses this file.
# Example:  .github/scripts/compile.sh week-01 week-02
set -u
BOARD="esp32:esp32:esp32s3"
LOG="$(mktemp)"
failed=()
count=0

compile() {      # $1 = title, $2 = folder, $3 = board options
  count=$((count + 1))
  if arduino-cli compile --fqbn "$BOARD$3" --warnings all "$2" >"$LOG" 2>&1; then
    echo "OK      $1   $(grep -oE 'Sketch uses [0-9]+ bytes \([0-9]+%\)' "$LOG")"
    grep -E '/week-[^:]*: warning:' "$LOG" | sed 's/^/          /' || true
  else
    failed+=("$1")
    echo "FAILED  $1"
    grep -E 'error|Error|undefined reference|not found' "$LOG" | head -30 | sed 's/^/          /'
  fi
}

for week in "$@"; do
  while IFS= read -r sketch; do
    folder="$(dirname "$sketch")"
    name="$(basename "$folder")"

    # The learner copies this file by hand. Here we do the same.
    if [ -f "$folder/secrets.example.h" ]; then cp "$folder/secrets.example.h" "$folder/secrets.h"; fi

    options=""
    case "$name" in
      w10_*|capstone_*) options=":FlashSize=8M,PartitionScheme=default_8MB" ;;
    esac
    compile "$name" "$folder" "$options"

    # Some labs can use the PC as a sensor. Compile that version too.
    if grep -q '^#define USB_PRACTICE 0' "$sketch"; then
      sed -i 's/^#define USB_PRACTICE 0/#define USB_PRACTICE 1/' "$sketch"
      compile "$name (USB practice)" "$folder" ":CDCOnBoot=cdc"
      sed -i 's/^#define USB_PRACTICE 1/#define USB_PRACTICE 0/' "$sketch"
    fi
  done < <(find "$week"* -name '*.ino' | sort)
done

echo
echo "Compiled: $count   Failed: ${#failed[@]}"
if [ "$count" -eq 0 ]; then echo "No sketch found. Something is wrong."; exit 1; fi
if [ "${#failed[@]}" -gt 0 ]; then printf '  %s\n' "${failed[@]}"; exit 1; fi
