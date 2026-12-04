# NineFin — Jellyfin client for legacy iOS 9

**NineFin is a native Jellyfin client for legacy iPhone and iPad devices running iOS 9.**  
It is written in Objective-C with Theos and targets 32-bit ARMv7 devices such as the iPhone 4S and older iPads.

NineFin is designed for people who want to keep using Jellyfin on legacy iOS hardware without relying on a modern browser or a current App Store client.

## Download prebuilt IPA

Prebuilt IPA files are provided in the GitHub Releases section, so you do **not** need to compile NineFin yourself if you only want to install the app.

**Latest release:** https://github.com/LukeLeFox/NineFin/releases/latest

Current public release:

- NineFin 0.8.0
- Bundle ID: `dev.luke.ninefin`
- iOS 9.0+
- ARMv7
- Prebuilt IPA included in the release assets

NineFin 0.8.0 is the current stable release. It adds an English interface and a more conservative transcoding profile for legacy decoders. Its prebuilt IPA is available from the latest GitHub Release.

> On legacy iOS 9 hardware, installation requires a compatible IPA sideload method. A jailbroken device with AppSync Unified is the recommended setup used during NineFin testing.

## Screenshots

| Home and Continue Watching | Library navigation |
|---|---|
| ![NineFin home screen](docs/screenshots/ninefin-home.png) | ![NineFin library side menu](docs/screenshots/ninefin-library-menu.png) |
| Server management | Add-server dialog |
| ![NineFin saved server list](docs/screenshots/ninefin-server-list.png) | ![NineFin add-server dialog](docs/screenshots/ninefin-server-dialog.png) |

The screenshots use documentation-only network addresses and contain no private server details.

## Features

- Jellyfin server login with credentials and sessions stored in the iOS Keychain
- Multiple saved servers and a selectable default server
- Home sections for Continue Watching, Next Up, recent movies, and recent series
- Library browsing, discovery, global search, and favorites
- Native HLS playback with configurable streaming quality
- Playback progress synchronization with Jellyfin
- Correct playback-completion reporting and watched-state handling
- Downloads for offline playback, managed directly from an item's detail screen
- A dedicated Downloads library with active-transfer progress and local storage controls
- A persistent FIFO download queue with one active transfer at a time
- Background downloads that continue while NineFin is suspended and are restored after relaunch
- Whole-season downloads with a single completion summary instead of one notification per episode
- Offline resume and watched-state tracking, queued safely while the server is unavailable
- Explicit online synchronization with conflict handling for server progress and completed items
- Audio-track and subtitle selection
- English and Italian interface, following the system language
- iPhone and iPad icon assets for iOS 9

## What's new in 0.8.0

- **English interface**: NineFin follows the system language. Devices set to Italian keep the Italian text; every other language gets English
- **Safer video transcoding**: the device profile sent to Jellyfin now requests 8-bit H.264 (baseline/main/high), at most 30 fps and stereo AAC. Without these limits a 10-bit source could be transcoded to H.264 High 10, which iOS 9 cannot decode
- iPad 2 (A5) is limited to 720p and H.264 level 3.1, as specified by Apple; other devices keep 1080p

## What's new in 0.7.5

NineFin 0.7.5 is a reliability release:

- Playback start and progress are reported correctly again on recent Jellyfin servers (`IsPaused` is now sent as a JSON boolean), so Continue Watching follows what you watch in NineFin
- Downloads interrupted by network errors or by force-quitting the app are recreated in the same queue position and resume from where they stopped when iOS provides resume data
- Downloaded media is excluded from iCloud/iTunes backups, and new downloads are refused when less than 500 MB of storage is free
- Deleting or re-downloading a file no longer discards offline progress that has not been synchronized yet
- "Go online and sync" can no longer get stuck, and playing a download from an item's detail screen while offline now records progress for later sync
- Video plays with sound even when the silent switch is on
- Libraries load 100 items at a time instead of stopping at 200
- Subtitles are off by default; choosing Off or Automatic is remembered for the next episodes
- Logging out from the app also forgets the saved password for that server
- Home refreshes only when its content changes, posters use a bounded memory cache, and the transcoding profile respects the H.264 limits of A5/A6 devices
- Launch images for full-screen display on 4-inch and larger iPhones

## What's new in 0.7.4

NineFin 0.7.4 makes larger offline downloads more reliable on iOS 9:

- Movies, episodes, and season batches enter a serial FIFO queue, with queued and active items shown separately in the Downloads screen
- Transfers use an iOS background session so they can continue while NineFin is suspended and can be restored after a relaunch
- Pending jobs are persisted without authentication tokens; NineFin rebuilds authenticated requests from the matching Keychain session
- A season download produces one final local notification summarizing completed and failed episodes
- Queue progress, cancellation, completion, and already-downloaded-file reconciliation remain consistent across foreground and background transitions

## Offline playback and synchronization

NineFin 0.7.4 includes a complete offline workflow for legacy devices:

- Download a movie or episode over an authenticated Jellyfin session
- Play downloaded media without a network connection
- Resume locally and mark playback as completed while offline
- Review or remove saved media from the **Downloads** screen
- Return online and synchronize queued progress with the same Jellyfin server and user account

When both the server and the offline device have newer playback information, NineFin resolves the state conservatively: completed items stay completed, server progress that is already ahead is preserved, and pending local progress is retained when it cannot be synchronized safely.

## Compatibility

NineFin is specifically intended as a **Jellyfin client for legacy iOS devices**.

- Deployment target: iOS 9.0
- Architecture: ARMv7 / 32-bit
- Toolchain SDK target: iOS 9.2
- Package format: IPA
- Tested on legacy iPhone/iPad hardware

The project intentionally keeps its legacy deployment settings in the `Makefile`. Changing the target SDK, deployment target, or architecture can break compatibility with the devices this app is intended to support.

## Build from source

Install [Theos](https://theos.dev/docs/installation) with an iOS 9.2 SDK, then run:

```sh
FINALPACKAGE=1 make package
```

The generated IPA is written to `packages/`. Build output, IPA files, local logs, and backup files are excluded from version control.

If you do not want to build from source, use the precompiled IPA from:

https://github.com/LukeLeFox/NineFin/releases/latest

## Search keywords

NineFin may also be useful to people searching for:

- Jellyfin iOS 9
- Jellyfin iPhone 4S
- Jellyfin legacy iOS client
- Jellyfin ARMv7
- Jellyfin old iPhone
- Jellyfin old iPad
- Jellyfin IPA
- Jellyfin client for jailbroken iOS

## Server security

NineFin permits arbitrary network loads so it can connect to legacy and local Jellyfin deployments. Prefer HTTPS whenever the server supports it, especially outside a trusted local network.

iOS 9 does not trust the current Let's Encrypt root certificate (ISRG Root X1, trusted from iOS 10), so a server using a Let's Encrypt certificate may refuse to connect. Use HTTP on a trusted local network or a certificate from a CA that iOS 9 trusts.


## Project website

The project page is part of the LukeLeFox site:

https://lukelefox.github.io/NineFin/

## Disclaimer

NineFin is an independent community project and is not affiliated with or endorsed by Jellyfin.

Jellyfin is a trademark of its respective owners.

## License

NineFin is available under the [MIT License](LICENSE).
