# Test version, for measuring only

Screen camera 0.9.0 (MaxGramser/tessera-plugins at 062ce6a, GPL-3.0-only), changed on 2026-12-28. Its version number is
0.9.100, to tell it from the official ones. One file of code differs:
`components/esp_video_camera/cfg/sc202cs.json`, the white filter of the SC202CS (M5Stack Tab5, reTerminal D1001).

| Limit | 0.9.0 | Test |
|---|---|---|
| Red against green | 0.573 to 0.9096 | 0.40 to 1.10 |
| Blue against green | 0.5368 to 0.9634 | 0.30 to 0.9634 |
| Green | 81 to 190 | 101 to 178 |

The green numbers only keep the brightness range as it was: the driver multiplies them by (1 + red + blue limit), so
the range of red + green + blue stays 171 to 546. A pixel counts for its colour, not for another brightness.

The camera's own white balance uses the same filter, so its picture can have a colour cast. Go back to the ordinary
Screen camera after the measurement.
