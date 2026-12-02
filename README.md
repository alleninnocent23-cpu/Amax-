# AMAX — Windows desktop application

This project wraps the existing AMAX.html interface in a native Win32 window using Microsoft Edge WebView2. It opens as its own desktop application window rather than launching a browser.

## Build on GitHub
The GitHub Actions workflow builds with MSVC on a hosted Windows runner and publishes an `AMAX-Windows-x64` artifact.

## Files and runtime
The artifact contains `AMAX.exe` and `AMAX.html`; keep them in the same folder. The target Windows PC must have the Microsoft Edge WebView2 Runtime installed. The app icon is embedded from `resources/icon.ico`.
