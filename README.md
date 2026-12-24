# Street Light Control Mini Project

Embedded C project for an LPC21xx-based street light controller. It combines an LDR/ADC input, RTC, keypad and character LCD to control and display the light state.

The main loop checks the configured time boundary, reads the ADC for light control and displays the time. The keypad menu sets time, date and schedule. Initial boundary variables are 19:00 and 06:30.

Key modules: `main_proj.c` (main loop), `ad.c` and `ldr.c` (ADC and sensor), `rtc_proj.c` (RTC), `kpm2.c` (keypad), `lcd.c` (LCD) and `ext_proj.c` (external input).

Build requires an LPC21xx device header and compatible ARM toolchain. A complete build/linker configuration is not included. Recent source edits have not been compiled or tested on hardware.

`mini_project.hex` and the `.o` files are earlier artifacts; the HEX predates the source edits and is not a verified build of the current source.

Media: [Project photo](project_photo_1_clear.jpeg) | [Project video](project_video.mp4)
