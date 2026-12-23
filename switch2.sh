#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")"
docker run --rm -v "$PWD:/work/TeslaNX2" -w /work/TeslaNX2 --entrypoint /bin/bash "${IMAGE:-ounce-devkit}" -ec '
test -f "$DEVKITPRO/libounce/switch2_rules"
if [ ! -f icon.jpg ]; then cp "$DEVKITPRO/libounce/default_icon.jpg" icon.jpg; fi
make clean
make -j2
mkdir -p dist/switch/TeslaNX2
cp TeslaNX2.nro dist/switch/TeslaNX2/
'
