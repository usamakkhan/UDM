# UDM Download Manager

UDM is a free, open-source download manager for Windows. It is built as an independent, modern alternative to Internet Download Manager (IDM): fast, dependable downloads; useful browser integration; and a desktop workflow that keeps files, queues, and history under control.

The goal is straightforward: give Windows users a capable download manager without a trial period, activation screen, or subscription.

The current release is UDM **12.24** with browser integration **0.75.88**. See the [release notes](docs/release-v12.24.md) and [complete changes since 12.21](docs/changelog-12.21-to-12.24.md). Recent work publishes complete co-created restart cohorts in one containing catalog write, removes a redundant shutdown write after a lost reply, and adds native accepted-parent capture groundwork. Default roots remain format four; independently accepted-parent continuation, consuming adoption/retirement and full IDM parity remain unfinished.

Every functional improvement gets a new application version under the [versioning policy](docs/versioning.md). Source versions, built candidates and published releases are tracked separately.

## Built for downloading

- Parallel HTTP and HTTPS downloads with dynamic range splitting, pause/resume, retries, and sequential fallback.
- Resume support that validates a refreshed link before reusing saved partial data.
- SHA-256 verification, protected file publication, collision handling, and Internet-zone marking.
- Support for ordinary files, unknown-size responses, and server configurations that do not allow ranges.
- Per-download and global speed limits, connection limits, quotas, and configurable retry behavior.

## Browser and video capture

UDM includes companion extensions for Chrome, Edge, and Firefox.

- Send links and selected page content directly to UDM.
- Detect supported recorded media and show available quality, container, and audio-track choices.
- Download supported clear HLS and static MP4 DASH streams with native segment handling and local audio/video merging.
- Preserve browser sign-in context during a supported handoff without exposing saved credentials in the browser UI.
- Recover interrupted automatic browser handoffs using saved ownership receipts, without replaying a request whose outcome is unknown.
- Refresh expired file links from the original page instead of discarding an incomplete download.

Browser media support intentionally has limits: DRM, live streams, and unsupported site-specific formats are not presented as downloadable files.

## Keep downloads organized

- Categories, folder rules, queues, history, search, and import/export.
- Daily, overnight, dated, and repeating schedules with configurable queue behavior.
- To schedule a direct link, open **Tasks → Schedule a new download…**. Choose the folder and filename, set a start date and optional stop date, and review the full path and settings before saving. The Options step includes retries, wake from sleep, maximum connections, and a per-file speed limit. For a waiting download in a stopped queue, right-click and choose **Schedule this download…**. Use **Edit download schedule…** to change the settings of a waiting one-time schedule.
- Batch links, drag and drop, clipboard offers, duplicate handling, and download properties.
- File Info, progress maps, speed reporting, completed-file actions, and tray notifications.
- Optional external scan command after a completed download.

## Connections and privacy controls

- Authenticated HTTP downloads and encrypted saved site-login data for the current Windows user.
- HTTP, SOCKS, and dial-up connection settings with explicit bypass rules.
- A signed network-monitor component for optional connection diagnostics. Starting it asks for administrator approval; normal downloads do not require elevation.
- Sensitive stored data is protected with Windows account encryption. Review download history and exports before sharing them, because captured URLs can contain private tokens.

## Install UDM

1. Download the x64 setup executable from [GitHub Releases](https://github.com/usamakkhan/UDM/releases).
2. Run the installer on Windows 10 or Windows 11 x64.
3. Install the browser extension using the instructions in [browser/README.md](browser/README.md).
4. Open UDM and add a link, capture one from a browser, or import a list.

The installer includes UDM, the required media helpers, browser-host registration, and the signed network runtime. Ordinary downloads do not require .NET or Node.js.

## UDM's goal

IDM is the benchmark UDM is working to compete with: a polished Windows download workflow, reliable resume behavior, useful browser capture, and strong transfer management. UDM is independently designed and implemented; it does not include IDM code, binaries, extensions, drivers, or artwork.

UDM is still evolving. Some advanced compatibility, media, localization, and distribution work remains. The project avoids claiming feature or speed parity where it has not been established.

## How UDM differs

There are many capable community download managers, and they make different tradeoffs. UDM is designed specifically as a Windows desktop application with an IDM-style workflow, while keeping its implementation independent.

- **Native Windows transfer path:** the desktop app is written in C++/MFC and uses Windows networking plus a bounded curl transport where explicit proxy routes require it. It is not a wrapper around a generic download UI or a web page.
- **Transfer integrity before convenience:** UDM verifies range responses before reusing partial data, protects downloaded-file publication, keeps browser handoff state durable, and asks for review when ownership of an interrupted browser download is uncertain.
- **Browser-to-desktop recovery:** companion extensions support Chrome, Edge, and Firefox. Captured downloads preserve supported request context and can recover from lost desktop acknowledgements without blindly replaying a request.
- **Native media workflow:** for supported clear media, UDM captures browser-provided stream information and manages its download, resume, track selection, and local merging through its own desktop workflow. DRM, paywalls, and unsupported streams are not bypassed.
- **A complete installed application:** the Windows setup installs the desktop app, browser-host registration, required media helpers, and the network runtime together. Users do not need a separate programming runtime for ordinary downloads.
- **No HTTPS interception:** IDM's network takeover can claim HTTPS downloads that its browser module did not see; UDM deliberately does not. Doing so would mean installing a UDM root certificate and decrypting every program's TLS traffic on the machine. UDM's extension already sees browser downloads in plaintext, and downloads started elsewhere reach UDM through the clipboard monitor, the Explorer "Download with UDM" verb, the `udm:` scheme and the command line. The optional network monitor observes plaintext HTTP only and reports HTTPS connections as endpoints.

These are product and engineering priorities, not claims that every alternative lacks the same capabilities. UDM's public goal is a dependable, independently built Windows download manager with clear limits and a familiar workflow.

## Source and contributions

The complete application source, browser integration, installer sources, tests, and technical notes are in this repository. UDM is free to use and welcomes issue reports and contributions.

UDM's original code and documentation are licensed under the [Apache License 2.0](LICENSE). Copyright 2026 UDM contributors. See [NOTICE](NOTICE) for attribution and third-party exclusions; bundled dependencies retain their own licenses.

## For developers

The native source and release package are version 11.94; the [current qualification](docs/writer-lifetime-11.94.md) separates built, tested and installed behavior. The older backend consolidation introduced with 0.84.0 remains historical context. See [backend validation and remaining scope](docs/backend-completion-20261002.md)
and the repeatable `native/test-backend.ps1` command. The [published validation records](docs/validation/2026-10-05/README.md) include sanitized logs, artifact hashes, and the distinction between R213 deployment and uninstalled Pause development.

- `native/` — C++17/MFC desktop app, transfer engine, native host, and monitor.
- `browser/` — Chrome, Edge, and Firefox extension sources.
- `drivers/` — network-monitor implementation and supporting materials.
- `tests/` — protocol, browser, and local-fixture test coverage.
- `docs/` — technical notes and compatibility records.

See [CHANGELOG.md](CHANGELOG.md) for release history and version comparisons. Build details are in [native/README.md](native/README.md).
