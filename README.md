<div align="center">

  <a href="https://attaky.com">
    <img alt="Attaky" src="./.github/attaky-logo-horizontal.png" width="32%" />
  </a>

  <h2>WadaMesh firmware for the Attaky Mesh series</h2>

  <p>
    <img src="https://img.shields.io/badge/board-Attaky_Core_1.0-C0252B?style=flat-square" alt="Attaky Core 1.0" />
    <a href="./LICENSE"><img src="https://img.shields.io/badge/license-GPL_3.0-blue?style=flat-square" alt="License" /></a>
    <a href="https://discord.attaky.com"><img src="https://img.shields.io/badge/Discord-attaky-5865F2?style=flat-square&logo=discord&logoColor=white" alt="Discord" /></a>
  </p>

  <a href="https://attaky.com">Attaky home</a>
  &nbsp;·&nbsp;
  <a href="https://discord.attaky.com">Discord</a>

</div>

> This repository is a fork of [WadaMesh](https://github.com/ALLFATHER-BV/wadamesh),
> originally developed by ALLFATHER-BV, last modified by Attaky on **2026-12-23** from
> upstream **`beta_112`**, to add support for the **Attaky Mesh series** of off-grid LoRa
> devices. Inherits WadaMesh's **GPL-3.0-or-later** license.

## Compatible devices

One firmware for every Attaky Mesh build on Attaky Core 1.0. It detects a LoRa / GPS or a
LoRa Pager module when it starts, and asks which LoRa Pager is fitted:

- **LoRa / GPS 1.0** — Mesh Pocket Junior, Mesh Deck Junior, Mesh Station Junior
- **LoRa Pager 1.0** — Mesh Pocket Pager, Mesh Deck Pager, Mesh Station Pager, and the
  Pocket, Deck, Portrait and T9 Pager 6X builds
- **LoRa Pager 1W 1.0** — Mesh Station Pager 1W, and the Pocket, Deck, Portrait and T9
  Pager 1W 6X builds

On T9 builds, type on the touchscreen: the T9 keys are not supported yet.

## What this fork adds on top of WadaMesh

- **Attaky Core 1.0 build target** — the `attaky_mesh_series_companion_radio_touch`
  PlatformIO environment
- **Display and touch** — the landscape touchscreen interface on the Attaky panel
- **LoRa and GPS** — off-grid mesh radio and positioning on the Attaky LoRa / GPS, LoRa Pager
  and LoRa Pager 1W modules, detected at startup
- **LoRa Pager extras** — microSD storage, notification buzzer and vibration
- **Region and transmit power** — the user picks the region and the LoRa Pager module; the
  power is set in dBm and limited for that region
- **Battery telemetry** — battery level from the Attaky power modules
- **Hardware keyboard** — the optional Attaky keyboard module alongside the on-screen
  keyboard, including the setup wizard

The Attaky board code lives in its own variant and build environment. A few small fixes
in the shared touch UI (keyboard focus in settings fields and the setup wizard, and a
storage guard) also apply to other boards; everything else in upstream WadaMesh is
unchanged.

## Build & flash

Install [PlatformIO](https://platformio.org/), clone this repository, then build or upload
the Attaky environment:

```bash
git clone -b release-master https://github.com/Attaky-Module/wadamesh.git
cd wadamesh
pio run -e attaky_mesh_series_companion_radio_touch
pio run -e attaky_mesh_series_companion_radio_touch -t upload --upload-port <port>
```

Or install it from the Attaky firmware store in your browser.

## Support

- **Attaky Mesh series / this fork** — Attaky [Discord](https://discord.attaky.com)
- **WadaMesh upstream firmware** — file at
  [`ALLFATHER-BV/wadamesh`](https://github.com/ALLFATHER-BV/wadamesh/issues)

---

# ↓ Upstream WadaMesh README ↓

<p align="center">
  <picture>
    <source media="(prefers-color-scheme: dark)" srcset="assets/wadamesh-readme-dark.svg">
    <img alt="WADAMESH" src="assets/wadamesh-readme-light.svg" width="440">
  </picture>
</p>

<p align="center"><b>A real touchscreen UI for your mesh radio.</b> &middot; open source &middot; GPL-3.0</p>

Touch-UI [MeshCore](https://github.com/meshcore-dev/MeshCore) companion-radio
firmware for the **LilyGo T-Deck / T-Deck Plus**, **Heltec V4 + TFT** and other boards
(ESP32-S3).

An LVGL touch UI (map, chat, contacts, channels, settings) split out of
[meshcomod](https://github.com/ALLFATHER-BV/meshcomod). The app depends on a
MeshCore fork via PlatformIO `lib_deps`.

## Boards

See **[DEVICES.md](DEVICES.md)** for the full support matrix, install paths and
per-board status.

- LilyGo T-Deck / T-Deck Plus: env `LilyGo_TDeck_companion_radio_touch` (stable)
- Heltec V4 + TFT + CHSC6x touch: env `heltec_v4_tft_companion_radio_usb_tcp_touch` (stable)
- Tanmatsu (ESP32-P4): built from `tanmatsu/` (ESP-IDF), ships via the Tanmatsu app store; [sideload guide](TANMATSU_SIDELOAD.md) for running your own build
- Elecrow ThinkNode M9: env `ThinkNode_M9_companion_radio_touch` (beta); [keyboard & d-pad guide](THINKNODE_M9_SHORTCUTS.md)
- RAK WisMesh Tap V2 (RAK3312): env `rak_tap_v2_companion_radio_touch` (beta)
- LilyGo T-Lora Pager: envs `tlora_pager_lr1121_companion_radio_touch` / `tlora_pager_sx1262_companion_radio_touch` (beta); [keyboard shortcuts](TLORA_PAGER_SHORTCUTS.md)
- Heltec V4-R8 + Expansion Kit V2: env `heltec_v4_r8_tft_companion_radio_usb_tcp_touch` (beta)
- LilyGo T-Display P4: built from `tdisplay_p4/` (ESP-IDF); AMOLED + SX1262 by default, with `WADA_P4_LCD=1` for TFT-LCD and `WADA_P4_LR2021=1` for LR2021 (beta)
- Seeed SenseCAP Indicator D1L: env `sensecap_indicator_companion_radio_touch` (experimental, community port, PR #682)
- Elecrow CrowPanel Advanced 10.1 (ESP32-P4): built from `crowpanel_p4_101/` (ESP-IDF), one image per board revision with `WADA_CP_REV=1.0|1.1|1.2` (experimental, not yet tested on hardware; requires an SX1262 in the wireless slot)
- Attaky Mesh Series: env `attaky_mesh_series_companion_radio_touch` (beta)
- Elecrow CrowPanel Advance 3.5: env `crowpanel_35_companion_radio_touch` (beta, hardware validation pending; requires an SX1262 in the expansion slot)
- Elecrow CrowPanel Advance 5.0: env `crowpanel_50_companion_radio_touch` (beta, hardware validation pending; requires an SX1262 in the wireless slot and the DIP switch set to it)
- LilyGo T-Watch S3: env `t_watch_s3_companion_radio_touch` (experimental, community port, PR #904)
- M5Stack Cardputer Zero (Linux, Raspberry Pi CM0) + Cap LoRa-1262: built from `web/` with `-DWADA_ZERO=ON` (`web/zero/build.sh`, release `wadamesh_<N>_arm64.deb` for apt and the CardputerZero app store, or the `wadamesh-zero.tar.gz` archive, from `scripts/build/zero-release.sh`), a native Linux app on the 1.9" LCD and keyboard that drives a MeshCore companion on the same Pi (community port, experimental); **[Cardputer Zero guide](CARDPUTER_ZERO.md)**

## Architecture

This repo holds only the **app**: the `companion_radio` glue, the `ui-touch`
LVGL UI, each board's glue/variants, and `platformio.ini`. The **MeshCore
core is not vendored here**: it's pulled as a library via `lib_deps` from the
[`ALLFATHER-BV/meshcomod`](https://github.com/ALLFATHER-BV/meshcomod) monorepo
(the same repo as the non-touch firmware), pinned by a lean source-only `core-*`
git tag. The touch-app files this repo owns (TouchPrefsStore, WifiRuntimeStore,
the transports, …) are dropped from the lib via `-DMC_VENDORED_TOUCH_APP` so they
aren't compiled twice. The build is byte-identical to the original in-tree
meshcomod firmware.

Lua apps use the on-device SDK described in [LUA_APPS.md](LUA_APPS.md). For
WAV/MP3 playback, including a ready-to-sideload transport test app and exact SD
and internal-storage paths, see [AUDIO_PLAYBACK_TESTING.md](AUDIO_PLAYBACK_TESTING.md).
Region discovery, known-region management, and per-channel flood scopes are
described in [REGIONS.md](REGIONS.md).

## Offline map tiles

Builds with a microSD card expose a **Transfer** app for authenticated browser
uploads over the local Wi-Fi network. WadaMesh accepts unpacked 256x256 PNG XYZ
tiles in a `z/x/y.png` directory tree.

PNG raster tiles can also be packed as PMTiles v3 archives and copied to the
SD card as `maps/<name>/<name>.pmtiles`; the archive basename must match its
directory, e.g. `maps/osm/osm.pmtiles` or `maps/osm-light/osm-light.pmtiles`.
Enable **Tiles from SD card**, then pick the archive under **Map options → Map
file**; the choice is remembered across restarts. Without a saved choice the
`osm` archive is used if present, otherwise the first one found. Archives are
read-only; tiles missing from the selected archive still load from the
`maps/osm/z/x/y.png` or `/tiles/z/x/y.jpg` layouts and the normal Wi-Fi tile
fallback, and **Folder tiles only** turns archives off. JPEG and vector
PMTiles archives are not supported. An archive larger than 4 GB needs an exFAT
card (FAT32 cannot hold a file that size); any size works there.

Picking an archive moves the zoom into its range if it is outside. With
**Tiles from SD card** on, **Map options → Zoom: map levels only** limits the
zoom slider and +/- buttons to the levels the map actually holds: the selected
archive's zoom range, or with **Folder tiles only** every `z` folder of the
`maps/osm/z/x/y` and `tiles/z/x/y` trees.

To create a compatible pack with [QGIS](https://qgis.org/):

1. Add a map source whose licence and service terms explicitly permit offline
  or bulk use. A self-hosted source is also suitable. Do **not** bulk-download
  from `tile.openstreetmap.org`: the official
  [OSM tile policy](https://operations.osmfoundation.org/policies/tiles/)
  prohibits offline downloads from that community service.
2. Frame only the area needed in the QGIS map canvas. Tile counts quadruple at
  every added zoom level, so a small region and a practical range such as
  zoom 8 through 16 are preferable to exporting an entire country at zoom 19.
3. Open **Processing Toolbox → Raster tools → Generate XYZ tiles (Directory)**.
4. Use the map-canvas extent, choose minimum and maximum zooms within 3–19,
  select **PNG**, set tile width and height to **256**, leave **Use inverted
  tile Y axis (TMS conventions)** disabled, and select an output directory.
5. Confirm the output contains paths such as `12/2048/1362.png`. If obtaining
  an existing pack instead, extract it first and confirm it has the same XYZ
  directory layout and that its provider permits offline use and redistribution.

To upload the pack:

1. Connect the device and the browser to the same Wi-Fi network.
2. Open **Transfer** from the device's app drawer, visit the displayed URL, and
  enter the six-digit session code.
3. Choose **Offline OSM map (/tiles)**, select the generated output folder, and
  start the upload. The browser ignores unrelated files and uploads valid tiles
  sequentially while preserving their coordinates.
4. Existing tiles are skipped by default, allowing an interrupted upload to be
  resumed. Enable **Replace existing map tiles** when intentionally refreshing
  a pack.
5. Close Transfer after completion. In **Map options**, disable **Topographic
  map** and enable **Tiles from SD card**. Disable Wi-Fi to verify that the
  uploaded area renders offline.

Individual PNG tiles must be no larger than 256 KB. Keep the map provider's
required attribution and licence information with any pack you distribute.

## Build

[PlatformIO](https://platformio.org/) pulls the core fork and all libraries
automatically:

```bash
pio run -e heltec_v4_tft_companion_radio_usb_tcp_touch   # Heltec V4 TFT
pio run -e LilyGo_TDeck_companion_radio_touch            # LilyGo T-Deck
pio run -e crowpanel_35_companion_radio_touch             # CrowPanel Advance 3.5
pio run -e crowpanel_50_companion_radio_touch             # CrowPanel Advance 5.0
# or just `pio run` to build the configured default environments
```

Flash with the NVS-preserving 4-component chain (bootloader / partitions /
boot_app0 / firmware at `0x0 / 0x8000 / 0xe000 / 0x10000`) so saved Wi-Fi
credentials survive, not a merged image, which 0xFF-pads and wipes NVS.

## Contributing

Contributions are welcome: see [CONTRIBUTING.md](CONTRIBUTING.md). One topic per
PR; inbound contributions are accepted under the project's GPL-3.0 license.

## License

**GPL-3.0-or-later**: see [LICENSE](LICENSE). wadamesh is copyleft: anyone who
distributes a build or a fork must also make their source available under the GPL.
This keeps the UI open and concentrates community effort instead of fragmenting it
into closed forks.

wadamesh incorporates and depends on
[MeshCore](https://github.com/meshcore-dev/MeshCore) (MIT, © Scott Powell /
rippleradios.com) and other third-party components; see [NOTICE](NOTICE) for the
full list and their licenses. MeshCore-derived files keep their MIT notices; the
combined work is distributed under the GPL (MIT is GPL-compatible). The MeshCore
fork that wadamesh builds against stays **MIT** on purpose, so its Wi-Fi/BLE hooks
remain upstreamable to MeshCore.
