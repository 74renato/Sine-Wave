#!/usr/bin/env bash
# Copia nel progetto, senza modificarli, i sorgenti originali di Surge XT Rack e del motore Surge.
#   bash tools/importa_surge.sh
set -euo pipefail
cd "$(dirname "$0")/.."
RACK_COMMIT=750f26c8fa2e9201c4184aab9b1f160337773e2f   # surge-rack
SURGE_COMMIT=304f6dc27ad61686098e563611e1beb5163f5056  # motore Surge usato da quel commit
CACHE=${SURGE_CACHE:-$HOME/.cache/surge-xt}
mkdir -p "$CACHE"

if [ ! -d "$CACHE/rack/.git" ]; then
    git clone -q https://github.com/surge-synthesizer/surge-rack.git "$CACHE/rack"
fi
git -C "$CACHE/rack" checkout -q $RACK_COMMIT

if [ ! -d "$CACHE/engine/.git" ]; then
    git clone -q --filter=blob:none --no-checkout https://github.com/surge-synthesizer/surge.git "$CACHE/engine"
fi
git -C "$CACHE/engine" sparse-checkout set src/common libs/sqlite-3.23.3 > /dev/null
git -C "$CACHE/engine" checkout -q $SURGE_COMMIT

D=src/original/surge
rm -rf $D; mkdir -p $D/rack $D/common $D/sqlite
cp "$CACHE"/rack/src/*.h "$CACHE/rack/src/XTModule.cpp" $D/rack/
cp "$CACHE/rack/LICENSE"* $D/ 2>/dev/null || true
cp -r "$CACHE"/engine/src/common/. $D/common/
cp "$CACHE"/engine/libs/sqlite-3.23.3/sqlite3.[ch] "$CACHE"/engine/libs/sqlite-3.23.3/sqlite3ext.h $D/sqlite/ 2>/dev/null || cp "$CACHE"/engine/libs/sqlite-3.23.3/sqlite3.[ch] $D/sqlite/
cp "$CACHE/engine/src/common/version.cpp.in" $D/common/ 2>/dev/null || true
echo "Surge XT importato in $D"
