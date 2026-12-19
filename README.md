# SpotPlus

Control Spotify Desktop without switching windows. SpotPlus is a small Windows utility written in C that uses Windows media sessions. No Spotify developer account or API key is required.

| NumPad + | Action |
| --- | --- |
| One tap | Play or pause after 300 ms |
| Two taps within 300 ms | Skip to the next track |

The main keyboard **+** stays available. SpotPlus checks for Spotify.exe every 750 ms and releases the keypad shortcut when the process exits. Closing the Spotify window may leave it running in the tray.

## Build and run

On 64-bit Windows with MSYS2 UCRT64 and GCC, open the UCRT64 shell in the repository directory.

```sh
gcc -Os -s -municode -mwindows Mini.c -o SpotPlus.exe -lruntimeobject -lshlwapi
./SpotPlus.exe
```

Start a track in the desktop app, switch to another window and try both gestures. The browser player is unsupported. If another app owns the shortcut, SpotPlus retries silently.

## Startup and removal

The app runs without a window. To start it at sign-in, press Win + R, enter `shell:startup` and place a shortcut to SpotPlus.exe there. To stop it, end SpotPlus.exe in Task Manager. Remove the shortcut to disable startup.

The optional `/test` argument simulates tap timing only. It cannot verify hotkey registration or actual playback.

Independent project, unaffiliated with Spotify.
