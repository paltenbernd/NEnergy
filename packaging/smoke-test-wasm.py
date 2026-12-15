#!/usr/bin/env python3
# SPDX-FileCopyrightText: 2026 Peter Altenbernd <peter.altenbernd@h-da.de>
# SPDX-License-Identifier: GPL-3.0-or-later
"""
Rauchtest fuer die Web-Version: startet build/wasm in einem Headless-Chromium,
wartet bis die Nachbarschaftskarte gezeichnet ist (blaue Stromleitungen) und
prueft, dass keine Fehler in der Browser-Konsole stehen.

    pip install playwright pillow && playwright install --with-deps chromium
    python3 packaging/smoke-test-wasm.py build/wasm build/wasm-screenshot.png
"""
import functools
import http.server
import io
import sys
import threading
import time

from PIL import Image
from playwright.sync_api import sync_playwright

WEB_DIR, SCREENSHOT = sys.argv[1], sys.argv[2]
TIMEOUT_S = 120
LINE_COLOUR = (132, 178, 242)  # Stromleitungen der Karte
TOLERANCE = 14
MIN_LINE_PIXELS = 2000


class Handler(http.server.SimpleHTTPRequestHandler):
    extensions_map = {**http.server.SimpleHTTPRequestHandler.extensions_map,
                      ".wasm": "application/wasm", ".js": "text/javascript"}

    def log_message(self, *args):
        pass


def line_pixels(png: bytes) -> int:
    data = Image.open(io.BytesIO(png)).convert("RGB").tobytes()
    count = 0
    for i in range(0, len(data), 3):
        if all(abs(data[i + k] - LINE_COLOUR[k]) <= TOLERANCE for k in range(3)):
            count += 1
    return count


def main() -> int:
    server = http.server.ThreadingHTTPServer(
        ("127.0.0.1", 0), functools.partial(Handler, directory=WEB_DIR))
    threading.Thread(target=server.serve_forever, daemon=True).start()
    url = f"http://127.0.0.1:{server.server_port}/index.html"

    errors = []
    with sync_playwright() as p:
        browser = p.chromium.launch()
        page = browser.new_page(viewport={"width": 1500, "height": 1000})
        page.on("console", lambda m: errors.append(m.text) if m.type == "error" else None)
        page.on("pageerror", lambda e: errors.append(str(e)))
        page.goto(url)

        start, lines, png = time.time(), 0, b""
        while time.time() - start < TIMEOUT_S:
            time.sleep(2)
            png = page.screenshot()
            lines = line_pixels(png)
            if lines >= MIN_LINE_PIXELS:
                break

        time.sleep(1)
        png = page.screenshot()
        lines = line_pixels(png)
        title = page.title()
        open(SCREENSHOT, "wb").write(png)
        browser.close()
    server.shutdown()

    print(f"Startzeit: {time.time() - start:.1f} s, Leitungspixel: {lines}, Titel: {title}")
    for e in errors:
        print(f"Konsolenfehler: {e}")

    if lines < MIN_LINE_PIXELS:
        print("FEHLER: Nachbarschaftskarte nicht sichtbar")
        return 1
    if errors:
        print("FEHLER: Fehler in der Browser-Konsole")
        return 1
    print("OK: Web-Version startet und zeigt die Nachbarschaft")
    return 0


if __name__ == "__main__":
    sys.exit(main())
