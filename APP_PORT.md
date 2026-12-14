# Our Sonic app port

This branch adds a Tauri 2 shell around the original HTML5 Canvas game and editor. Existing JavaScript, level data, objects, and sprites stay in their original locations.

## Targets
- Android APK with touch controls and fullscreen canvas.
- Windows, Linux, and macOS desktop builds with mouse and keyboard.
- One shared engine and one HTML entry point.

## Local development
Install Node.js 22, Rust stable, and the platform prerequisites documented by Tauri 2.

```sh
npm install
npm run dev
```

## Android
Install Android Studio, the Android SDK, and NDK:

```sh
npm run android:init
npm run android:build
```

The APK is generated under `src-tauri/gen/android/app/build/outputs/apk/`.

## Desktop
```sh
npm run build
```

GitHub Actions builds Windows, Linux, macOS, and Android. Desktop builds are published as draft prereleases; Android is uploaded as a workflow artifact.

## Local data
`javascript/platform-bridge.js` implements the legacy `OurSonic.SonicLevels` callback API using IndexedDB. Bundled levels and objects load from `Content/`; new saves stay on the device and do not need the ASP.NET service or its hard-coded Windows paths.

## Migration status
This is the first app-shell milestone. Verify level loading, object editing, image import, and controls on each platform before considering the port feature-complete.
