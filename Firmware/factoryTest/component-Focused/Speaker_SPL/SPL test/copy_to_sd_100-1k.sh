#!/usr/bin/env bash
# From an AI
# For copying MP3 files in the required order for Krake.
# 20260105
# Forrest Lee Erickson
# for Public Invention

set -e

# ------------------------
# CONFIGURATION
# ------------------------
SRC_DIR="$(pwd)"   # directory containing MP3 files
DST_DIR="/d"       # SD card root (H:\ in Windows)
EXT="mp3"          # extension of audio files
# ------------------------

echo "DEBUG: Source directory: $SRC_DIR"
echo "DEBUG: Destination directory: $DST_DIR"

# Check that destination exists
if [[ ! -d "$DST_DIR" ]]; then
    echo "ERROR: SD card mount not found at $DST_DIR"
    exit 1
fi

# List MP3 files in source
#MP3_FILES=("${SRC_DIR}"/*."$EXT")
#if [ ${#MP3_FILES[@]} -eq 0 ]; then
#    echo "ERROR: No .$EXT files found in $SRC_DIR"
#    exit 1
#fi

MP3_FILES=(
    "${SRC_DIR}/Ok000.mp3"
    "${SRC_DIR}/sweep_full_-6dBFS.mp3"
    "${SRC_DIR}/01_1kHz_reference_tone_-6dBFS.mp3"
    "${SRC_DIR}/tone_07_400Hz.mp3"
    "${SRC_DIR}/white_noise.mp3"
    "${SRC_DIR}/sweep_100-1000Hz.mp3"
    #"${SRC_DIR}/Muted006.mp3"
    #"${SRC_DIR}/Unmuted007.mp3"
    #"${SRC_DIR}/Help008.mp3"
)


echo "DEBUG: Found ${#MP3_FILES[@]} MP3 files in source:"
for f in "${MP3_FILES[@]}"; do
    echo "  $(basename "$f")"
done
echo

# Copy files to SD card (keep original filenames)
echo "Copying MP3 files to SD card..."

for FILE in "${MP3_FILES[@]}"; do
    BASENAME=$(basename "$FILE")
    DST_FILE="${DST_DIR}/${BASENAME}"
    echo "Copying $BASENAME -> $DST_FILE"
    cp "$FILE" "$DST_FILE"
done

sync
echo
echo "All files copied successfully. Safely eject the SD card before use."