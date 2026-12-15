#!/usr/bin/env bash
# SPDX-FileCopyrightText: 2026 Peter Altenbernd <peter.altenbernd@h-da.de>
# SPDX-License-Identifier: GPL-3.0-or-later
#
# Builds NEnergy with qmake (including the unit tests, which run
# automatically during "make") and creates the Debian package
#   build/nenergy_<version>_<arch>.deb
#
# Usage:   ./packaging/build-deb.sh
# Options: QMAKE=/path/to/qmake6  JOBS=<n>  (environment variables)
#
# Build requirements (Ubuntu 24.04 / TUXEDO OS):
#   sudo apt install build-essential qt6-base-dev qt6-base-dev-tools \
#                    qt6-l10n-tools dpkg-dev

set -euo pipefail

# Prints a progress message.
info() {
    printf '\033[1;34m==>\033[0m %s\n' "$*"
}

# Prints an error and terminates the script.
fail() {
    printf '\033[1;31mError:\033[0m %s\n' "$*" >&2
    exit 1
}

ROOT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
BUILD_DIR="${ROOT_DIR}/build"
QT_BUILD_DIR="${BUILD_DIR}/qt"
STAGE_DIR="${BUILD_DIR}/deb-root"
PACKAGING_DIR="${ROOT_DIR}/packaging"
JOBS="${JOBS:-$(nproc)}"

PACKAGE="nenergy"
VERSION="$(sed -n 's/^NENERGY_VERSION *= *//p' "${ROOT_DIR}/src/common.pri")"
[ -n "${VERSION}" ] || fail "could not read NENERGY_VERSION from src/common.pri"
ARCH="$(dpkg --print-architecture)"
DEB_FILE="${BUILD_DIR}/${PACKAGE}_${VERSION}_${ARCH}.deb"
ICON_PATH="/usr/share/icons/hicolor/256x256/apps/nenergy.png"

# Locate qmake for Qt 6.
if [ -z "${QMAKE:-}" ]; then
    for candidate in qmake6 /usr/lib/qt6/bin/qmake qmake; do
        if command -v "${candidate}" >/dev/null 2>&1; then
            QMAKE="${candidate}"
            break
        fi
    done
fi
[ -n "${QMAKE:-}" ] || fail "qmake for Qt 6 not found (install qt6-base-dev-tools)"
"${QMAKE}" -query QT_VERSION | grep -q '^6\.' || fail "${QMAKE} is not a Qt 6 qmake"
for tool in dpkg-deb dpkg-shlibdeps; do
    command -v "${tool}" >/dev/null 2>&1 || fail "${tool} not found (install dpkg-dev)"
done

info "Building ${PACKAGE} ${VERSION} (${ARCH}) with $("${QMAKE}" -query QT_VERSION | sed 's/^/Qt /')"
mkdir -p "${QT_BUILD_DIR}"
(
    cd "${QT_BUILD_DIR}"
    "${QMAKE}" "${ROOT_DIR}/NEnergy.pro" CONFIG+=release PREFIX=/usr
    info "Compiling and running the unit tests"
    make -j"${JOBS}"
)

info "Installing into the staging directory"
if [ -d "${STAGE_DIR}" ]; then
    find "${STAGE_DIR}" -mindepth 1 -delete
fi
mkdir -p "${STAGE_DIR}"
make -C "${QT_BUILD_DIR}/src/app" install INSTALL_ROOT="${STAGE_DIR}" >/dev/null
strip --strip-unneeded --remove-section=.comment --remove-section=.note "${STAGE_DIR}/usr/bin/nenergy"

# The desktop entry must reference the icon with an absolute path.
DESKTOP_FILE="${STAGE_DIR}/usr/share/applications/de.h_da.NEnergy.desktop"
grep -qx "Icon=${ICON_PATH}" "${DESKTOP_FILE}" || fail "desktop file does not use the absolute icon path"
[ -f "${STAGE_DIR}${ICON_PATH}" ] || fail "icon ${ICON_PATH} is missing in the package"
[ -f "${STAGE_DIR}/usr/share/metainfo/de.h_da.NEnergy.metainfo.xml" ] || fail "AppStream metainfo is missing"

info "Adding documentation"
DOC_DIR="${STAGE_DIR}/usr/share/doc/${PACKAGE}"
install -D -m 0644 "${PACKAGING_DIR}/debian/copyright" "${DOC_DIR}/copyright"
install -D -m 0644 "${ROOT_DIR}/README.md" "${DOC_DIR}/README.md"
gzip -9 -n -c "${PACKAGING_DIR}/debian/changelog" > "${DOC_DIR}/changelog.gz"
chmod 0644 "${DOC_DIR}/changelog.gz"
install -d "${STAGE_DIR}/usr/share/man/man1"
gzip -9 -n -c "${PACKAGING_DIR}/nenergy.1" > "${STAGE_DIR}/usr/share/man/man1/nenergy.1.gz"

info "Determining dependencies"
SHLIBS_TMP="$(mktemp -d)"
mkdir -p "${SHLIBS_TMP}/debian"
printf 'Source: %s\n\nPackage: %s\nArchitecture: any\n' "${PACKAGE}" "${PACKAGE}" > "${SHLIBS_TMP}/debian/control"
SHLIB_DEPENDS="$(cd "${SHLIBS_TMP}" && dpkg-shlibdeps -O "${STAGE_DIR}/usr/bin/nenergy" 2>/dev/null | sed -n 's/^shlibs:Depends=//p')"
rm -r "${SHLIBS_TMP}"
[ -n "${SHLIB_DEPENDS}" ] || fail "dpkg-shlibdeps did not return any dependencies"
# The SQLite driver is a plugin and therefore not found by dpkg-shlibdeps.
DEPENDS="${SHLIB_DEPENDS}, libqt6sql6-sqlite"

info "Writing DEBIAN/control"
mkdir -p "${STAGE_DIR}/DEBIAN"
INSTALLED_SIZE="$(du -sk --exclude=DEBIAN "${STAGE_DIR}" | cut -f1)"
sed -e "s|@VERSION@|${VERSION}|" \
    -e "s|@ARCH@|${ARCH}|" \
    -e "s|@SIZE@|${INSTALLED_SIZE}|" \
    -e "s|@DEPENDS@|${DEPENDS}|" \
    "${PACKAGING_DIR}/debian/control.in" > "${STAGE_DIR}/DEBIAN/control"
(
    cd "${STAGE_DIR}"
    find usr -type f -print0 | sort -z | xargs -0 md5sum > DEBIAN/md5sums
)
find "${STAGE_DIR}" -type d -exec chmod 0755 {} +
find "${STAGE_DIR}/usr" -type f -exec chmod 0644 {} +
chmod 0755 "${STAGE_DIR}/usr/bin/nenergy"
chmod 0644 "${STAGE_DIR}/DEBIAN/control" "${STAGE_DIR}/DEBIAN/md5sums"

info "Building ${DEB_FILE}"
rm -f "${DEB_FILE}"
dpkg-deb --root-owner-group -Zxz --build "${STAGE_DIR}" "${DEB_FILE}" >/dev/null

if command -v lintian >/dev/null 2>&1; then
    info "Running lintian (informational)"
    lintian --tag-display-limit 0 "${DEB_FILE}" || true
fi

info "Done: ${DEB_FILE}"
echo "Install with: sudo apt install ${DEB_FILE}"
