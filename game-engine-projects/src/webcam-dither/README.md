# Webcam Projects

This folder groups the webcam-to-pixel experiments built with `olcPixelGameEngine` and Windows
Media Foundation. All four capture frames from the default webcam and render them in a
low-resolution, pixelated style.

- **Webcam to Pixels** — pixelated color view.
- **Webcam to Pixels Black and White** — grayscale conversion.
- **Webcam to Pixels Dither** — grayscale with 2x2 dithering.
- **Webcam to Pixels Dither Colors** — color bands with 2x2 dithering.

All projects are Windows-only and require a webcam. They share the same build command:

```powershell
g++ -o main.exe main.cpp -luser32 -lgdi32 -lopengl32 -lgdiplus -lShlwapi -ldwmapi -lmf -lmfplat -lmfreadwrite -lmfuuid -lole32 -loleaut32 -luuid -static -std=c++17
```

---

## Webcam to Pixels

Captures frames from the default webcam and samples them pixel-by-pixel into a `320x240` screen
with scaled-up pixels, producing a retro pixelated live camera view.

![Webcam Capture](../../images/webcam-capture.png)

---

## Webcam to Pixels Black and White

Same pipeline, but converts each sampled pixel to grayscale before drawing. Includes several
conversion methods:

- `ToGreyWeightedMethod` — luminance `0.299 R + 0.587 G + 0.114 B` (default)
- `ToGreyAverageMethod` — `(R + G + B) / 3`
- `ToGreyDesaturationMethod` — `(max + min) / 2`
- `ToGreyThresholdMethod` — binary black/white

![Webcam Capture - Black and White](../../images/webcam-capture-pb.png)

---

## Webcam to Pixels Dither

Converts each sampled pixel to luminance and splits brightness into black, dark gray, gray, and
white bands, then uses a 2x2 dither pattern to mix each shade pair. Keeps more visual detail than
a plain threshold.

![Webcam Dither](../../images/web-cam-dither.png)

---

## Webcam to Pixels Dither Colors

Converts each sampled pixel to HSV, groups the hue into strong color bands (red, yellow, green,
cyan, blue, magenta), and uses a 2x2 dither pattern to represent brightness between a foreground
and background color.

![Webcam Dither Colors](../../images/web-cam-dither-colors.png)
