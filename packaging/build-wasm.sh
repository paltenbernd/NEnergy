#!/usr/bin/env bash
# SPDX-FileCopyrightText: 2026 Peter Altenbernd <peter.altenbernd@h-da.de>
# SPDX-License-Identifier: GPL-3.0-or-later
#
# Baut die Web-Version (WebAssembly) von NEnergy.
#
#   source /pfad/zu/emsdk/emsdk_env.sh
#   QT_WASM=~/Qt/6.12.1/wasm_singlethread ./packaging/build-wasm.sh
#
# Ergebnis:
#   build/wasm/                        Dateien fuer den Webserver (index.html, *.js, *.wasm, ...)
#   build/nenergy-web-<Version>.tar.gz dasselbe als Archiv
#
# Benoetigt: Qt fuer WebAssembly (wasm_singlethread) samt passendem Desktop-Qt,
# und genau die Emscripten-Version, mit der dieses Qt gebaut wurde
# (Qt 6.12.x: Emscripten 5.0.5). Die Unit-Tests laufen nur im Desktop-Build
# (./packaging/build-deb.sh).
set -euo pipefail

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
BUILD="$ROOT/build"
OBJ="$BUILD/wasm-obj"
OUT="$BUILD/wasm"

VERSION="$(sed -n 's/^NENERGY_VERSION *= *//p' "$ROOT/src/common.pri" | tr -d '[:space:]')"
[ -n "$VERSION" ] || { echo "NENERGY_VERSION nicht in src/common.pri gefunden" >&2; exit 1; }

: "${QT_WASM:?QT_WASM auf das Qt-WebAssembly-Verzeichnis setzen, z. B. ~/Qt/6.12.1/wasm_singlethread}"
QMAKE="$QT_WASM/bin/qmake"
[ -x "$QMAKE" ] || { echo "qmake nicht gefunden: $QMAKE" >&2; exit 1; }

command -v em++ >/dev/null || { echo "em++ nicht gefunden - vorher 'source emsdk_env.sh' ausfuehren" >&2; exit 1; }
echo "==> $(em++ --version | head -1)"
echo "==> Qt: $("$QMAKE" -query QT_VERSION)"

echo "==> Baue NEnergy $VERSION fuer WebAssembly"
rm -rf "$OBJ" "$OUT"
mkdir -p "$OBJ" "$OUT"

( cd "$OBJ" && "$QMAKE" "$ROOT/NEnergy.pro" CONFIG+=release && make -j"$(nproc)" )

APP="$OBJ/src/app"
for f in nenergy.js nenergy.wasm qtloader.js; do
    install -m 644 "$APP/$f" "$OUT/$f"
done
[ -f "$APP/qtlogo.svg" ] && install -m 644 "$APP/qtlogo.svg" "$OUT/qtlogo.svg"

# Startseite: von Qt erzeugte HTML-Datei als index.html, mit lesbarem Titel
sed -e 's|<title>nenergy</title>|<title>NEnergy – Neighbourhood Energy</title>|' "$APP/nenergy.html" > "$OUT/index.html"
chmod 644 "$OUT/index.html"
install -m 644 "$ROOT/resources/icons/nenergy.svg" "$OUT/favicon.svg"
sed -i 's|</head>|  <link rel="icon" type="image/svg+xml" href="favicon.svg">\n</head>|' "$OUT/index.html"

# Vorkomprimierte Dateien fuer nginx "gzip_static on"
for f in nenergy.js nenergy.wasm qtloader.js index.html; do
    gzip -9 -k -n "$OUT/$f"
done

tar -C "$OUT" -czf "$BUILD/nenergy-web-$VERSION.tar.gz" .

echo "==> Fertig: $OUT"
ls -la "$OUT"
echo "==> Archiv: $BUILD/nenergy-web-$VERSION.tar.gz"
