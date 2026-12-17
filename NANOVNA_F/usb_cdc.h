/* Experimental F1 PC Link mode; GPL-3.0-or-later. */
#pragma once
void f1_usb_start(void);
void f1_usb_poll(void);
void f1_usb_stop(void);

#define F1_USB_NOTE "#PC LINK\nConnect the USB data cable. Use NanoVNA Saver or a serial terminal.\n#S11 + S21\nOn-demand sweeps. Default RAW for PC calibration; cal on uses device corrections. No Flash writes.\n#EXIT\nUnplug USB and press the middle hardware key to return to RF Toolbox."
