# Adaptive Street Light Control Using Time and Environmental Illumination

Embedded C project for an LPC21xx-based street light controller. It combines an LDR/ADC input, RTC, keypad and character LCD to control and display the light state.

The main loop checks the configured time boundary, reads the ADC for light control and displays the time. The keypad menu sets time, date and schedule. Initial boundary variables are 19:00 and 06:30.

Key modules: `main_proj.c` (main loop), `ad.c` and `ldr.c` (ADC and sensor), `rtc_proj.c` (RTC), `kpm2.c` (keypad), `lcd.c` (LCD) and `ext_proj.c` (external input).

Build check: A fresh Keil uVision4 project targeting NXP LPC2129, using the vendor Startup.s and all eight C files in this repository, rebuilt with 0 errors and 0 warnings at commit f9bac44. To reproduce, create a project for LPC2129, add Keil's Startup.s and ad.c, delay.c, ext_proj.c, kpm2.c, lcd.c, ldr.c, main_proj.c and rtc_proj.c, then rebuild. The project configuration and vendor startup source are not included here. Hardware behavior has not been tested.

`mini_project.hex` and the `.o` files are earlier artifacts; the HEX predates the source edits and is not a verified build of the current source.

Media: [Project photo](project_photo_1_clear.jpeg) | [Project video](project_video.mp4)
