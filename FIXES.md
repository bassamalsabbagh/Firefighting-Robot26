# Fixes 4.12.2026

Every changed spot in the code has a `fixes 4.12.2026` comment, so you can find it by searching for that text.

- **Original code:** commit `b320b11` (same as `ps3controller/src/mac_address.cpp` on the PC)
- **Fixed code:** commit `79be765`

---

## What was fixed

### 1. Robot crawled over color markers
**File:** `src/main.cpp`, in `lineFollow()`

**Before:** on a red or green marker, the robot stopped for 0.5 s, moved for about 0.15 s, saw the marker again and stopped again. It kept doing this until it was off the marker.

**Now:** the robot stops **once** for 0.5 s, then drives forward for 0.3 s with the color sensor ignored, so it gets past the marker. After that it goes back to following the line.

These two settings are at the top of `main.cpp`:

| Setting | Value | What it does |
|---|---|---|
| `MARKER_PAUSE_MS` | 500 | How long it stops on the marker |
| `MARKER_PASS_MS` | 300 | How long it drives forward to get off the marker. Increase it if the robot stops on the same marker twice. |

### 2. Controller ignored during the marker stop
**File:** `src/main.cpp`

**Before:** the stop used `delay(500)`, which freezes the whole program, so pressing Triangle during the stop did nothing.

**Now:** the stop is timed with `millis()`, so the controller keeps working. Switching mode with Triangle also cancels a marker stop that is in progress (`markerState = MARKER_NONE`).

### 3. Removed unused library
**File:** `platformio.ini`

**Before:** `madhephaestus/ESP32Servo` was in `lib_deps`, but the code never uses it, and downloading it was breaking the build.

**Now:** removed. If you add servos (an arm, for example), put this line back under `lib_deps`:

```ini
    madhephaestus/ESP32Servo
```

---

## How to revert

### Option A: undo everything with git (easiest)
In the `Firefighting-Robot26` folder:

```bash
git revert 79be765
git push
```

This makes a new commit that puts the code back to the original. It doesn't delete any history, so you can redo the fixes later with `git revert` on that new commit.

### Option B: get back only the original code file
```bash
git checkout b320b11 -- src/main.cpp
git commit -m "Back to original main.cpp"
git push
```

Do the same with `platformio.ini` in place of `src/main.cpp` to get the old library list back.

### Option C: without git
- **On GitHub:** open the repo, click **Commits**, open the first commit ("Firefighting robot: ESP32 + PS4 controller..."), and copy `src/main.cpp` from there.
- **On the PC:** the original is still in `D:\Games\ESP32\ps3controller\src\mac_address.cpp`, unchanged.

### Option D: revert only fix #1 and #2 by hand
In `src/main.cpp`:

1. Delete the `MarkerState` block near the top (the `enum MarkerState`, `markerState`, `markerTimer`, `MARKER_PAUSE_MS` and `MARKER_PASS_MS` lines).
2. In `lineFollow()`, delete the `if (markerState == MARKER_PAUSE)` and `if (markerState == MARKER_PASS)` blocks.
3. Replace the color-detected block with the original:

   ```cpp
   if (lastColor == COLOR_RED || lastColor == COLOR_GREEN) {
     stopMotors();
     delay(500);
     lastColor = COLOR_OTHER;
     return;
   }
   ```

4. In `loop()`, delete the line `markerState = MARKER_NONE;` from the Triangle mode toggle.
