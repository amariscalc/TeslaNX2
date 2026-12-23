#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")"
docker run --rm -v "$PWD:/work/TeslaNX2" -w /work/TeslaNX2 --entrypoint /bin/bash "${IMAGE:-ounce-devkit}" -ec '
test -f "$DEVKITPRO/libounce/switch2_rules"
if [ ! -f icon.jpg ]; then cp "$DEVKITPRO/libounce/default_icon.jpg" icon.jpg; fi
mkdir -p romfs/fonts
if [ ! -s romfs/fonts/dashboard.ttf ]; then
  font=$(find /usr/share/fonts /opt/devkitpro -type f \( -iname "DejaVuSans.ttf" -o -iname "LiberationSans-Regular.ttf" -o -iname "NotoSans-Regular.ttf" \) -print -quit 2>/dev/null || true)
  if [ -z "$font" ]; then echo "Missing font: place a redistributable TTF at romfs/fonts/dashboard.ttf"; exit 1; fi
  cp "$font" romfs/fonts/dashboard.ttf
fi
make clean
make -j2
mkdir -p dist/switch/TeslaNX2
cp TeslaNX2.nro dist/switch/TeslaNX2/
'
