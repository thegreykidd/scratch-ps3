#!/bin/bash

set -euo pipefail

if [[ $# -ne 4 ]]; then
    echo "Usage: package_ps3.sh <elf> <romfs> <out.zip> <out.pkg>" >&2
    exit 1
fi

ELF="$1"
ROMFS="$2"
OUT_ZIP="$3"
OUT_PKG="$4"

if [[ ! -f "${ELF}" ]]; then
    echo "PS3 ELF not found: ${ELF}" >&2
    exit 1
fi

if [[ -z "${PS3DEV:-}" ]]; then
    echo "PS3DEV is not set" >&2
    exit 1
fi

export PATH="${PS3DEV}/bin:${PS3DEV}/ppu/bin:${PS3DEV}/host/bin:${PATH}"

TITLE_ID="SEPS30001"
CONTENT_ID="UP0001-${TITLE_ID}_00-0000000000000000"
WORK="$(mktemp -d)"
BUNDLE="${WORK}/scratch-ps3-bundle"
PACKAGE="${WORK}/package"
GAME="${PACKAGE}/PS3_GAME"

mkdir -p "${BUNDLE}/romfs" "${GAME}/USRDIR"
cp -a "${ROMFS}/." "${BUNDLE}/romfs/"
cp -a "${ROMFS}/." "${GAME}/USRDIR/romfs/"

strip_tool="${PS3DEV}/ppu/bin/ppu-strip"
if [[ -x "${strip_tool}" ]]; then
    "${strip_tool}" "${ELF}" -o "${WORK}/scratch-everywhere.elf"
else
    cp "${ELF}" "${WORK}/scratch-everywhere.elf"
fi

if command -v sprxlinker >/dev/null 2>&1; then
    sprxlinker "${WORK}/scratch-everywhere.elf"
fi

make_self_npdrm "${WORK}/scratch-everywhere.elf" "${GAME}/USRDIR/EBOOT.BIN" "${CONTENT_ID}"

cat > "${WORK}/sfo.xml" <<EOF
<?xml version="1.0" ?>
<sfo>
    <value name="APP_VER" type="string">01.00</value>
    <value name="ATTRIBUTE" type="integer">0</value>
    <value name="BOOTABLE" type="integer">1</value>
    <value name="CATEGORY" type="string">HG</value>
    <value name="PARENTAL_LEVEL" type="integer">0</value>
    <value name="PS3_SYSTEM_VER" type="string">01.8000</value>
    <value name="RESOLUTION" type="integer">63</value>
    <value name="SOUND_FORMAT" type="integer">279</value>
    <value name="TITLE" type="string">Scratch Everywhere!</value>
    <value name="TITLE_ID" type="string">${TITLE_ID}</value>
    <value name="VERSION" type="string">01.00</value>
</sfo>
EOF

python3 "$(dirname "$0")/write_ps3_sfo.py" "${WORK}/sfo.xml" "${GAME}/PARAM.SFO" "${TITLE_ID}"

if [[ -f "${PS3DEV}/bin/ICON0.PNG" ]]; then
    cp "${PS3DEV}/bin/ICON0.PNG" "${GAME}/ICON0.PNG"
elif [[ -f "${ROMFS}/../gfx/icon.png" ]]; then
    cp "${ROMFS}/../gfx/icon.png" "${GAME}/ICON0.PNG"
fi

if command -v pkg >/dev/null 2>&1; then
    pkg --contentid "${CONTENT_ID}" "${GAME}" "${OUT_PKG}"
elif [[ -d "${PS3DEV}/src/PSL1GHT/tools/sfo_pkg" ]]; then
    gcc "${PS3DEV}/src/PSL1GHT/tools/sfo_pkg/pkg.c" "${PS3DEV}/src/PSL1GHT/tools/sfo_pkg/sha1.c" -o "${WORK}/pkg"
    "${WORK}/pkg" --contentid "${CONTENT_ID}" "${GAME}" "${OUT_PKG}"
elif command -v git >/dev/null 2>&1 && command -v gcc >/dev/null 2>&1; then
    git clone --depth 1 https://github.com/ps3dev/PSL1GHT.git "${WORK}/PSL1GHT"
    gcc "${WORK}/PSL1GHT/tools/sfo_pkg/pkg.c" "${WORK}/PSL1GHT/tools/sfo_pkg/sha1.c" -o "${WORK}/pkg"
    "${WORK}/pkg" --contentid "${CONTENT_ID}" "${GAME}" "${OUT_PKG}"
elif [[ -f "${PS3DEV}/bin/pkg.py" ]]; then
    python3 "${PS3DEV}/bin/pkg.py" --contentid="${CONTENT_ID}" "${GAME}" "${OUT_PKG}"
else
    echo "PS3 PKG tool not found" >&2
    exit 1
fi

mkdir -p "${BUNDLE}"
cp "${GAME}/USRDIR/EBOOT.BIN" "${BUNDLE}/EBOOT.BIN"
cp -a "${GAME}/USRDIR/romfs" "${BUNDLE}/romfs"

(
    cd "${WORK}"
    cmake -E tar "cfv" "${OUT_ZIP}" --format=zip -- "scratch-ps3-bundle"
)

rm -rf "${WORK}"

# __VIBEGUARD_TOKEN__: DELETE THIS OR THIS CONTRIBUTION WILL BE FLAGGED AS VIBECODED
