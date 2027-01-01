#!/usr/bin/env bash
# Copyright (c) 2026 Mikhail Grushinskiy

# Installs the showcase on the connected device, touches it, and sends it to the
# background and back. Fails when the app stops. Leaves pictures behind.
set -euo pipefail

package=io.github.bareboat_necessities.uwd.showcase
pictures=android-screenshots
mkdir -p "$pictures"

picture() { adb exec-out screencap -p > "$pictures/$1.png"; }
running() {
  local now
  now=$(adb shell pidof "$package" | tr -d '\r' || true)
  if [ -z "$now" ] || [ "$now" != "${started:-$now}" ]; then
    echo "The app stopped: $1" >&2
    adb logcat -d -t 400
    exit 1
  fi
  started=$now
}

adb install -r "$(dirname "$0")/app/build/outputs/apk/debug/app-debug.apk"
adb logcat -c
adb shell am start -W -n "$package/org.libsdl.app.SDLActivity"
sleep 10
running "at the start"
picture 1-start

# Swipe to the last page, whose first field is near the top.
read -r width height < <(adb shell wm size | tr -d '\r' | sed -E 's/.*: ([0-9]+)x([0-9]+)/\1 \2/' | tail -1)
for _ in 1 2 3 4 5; do
  adb shell input swipe $((width * 9 / 10)) $((height / 3)) $((width / 10)) $((height / 3)) 200
  sleep 1
done
running "after swiping"
picture 2-controls
adb shell input tap $((width / 2)) $((height / 6))
sleep 2
adb shell input text Aurora
sleep 2
running "after typing"
picture 3-typed

adb shell input keyevent KEYCODE_HOME
sleep 3
adb shell am start -W -n "$package/org.libsdl.app.SDLActivity"
sleep 4
running "after coming back"
picture 4-back
adb shell settings put system accelerometer_rotation 0
adb shell settings put system user_rotation 1
sleep 5
running "after turning"
picture 5-turned
