/* RF Toolbox build-time capabilities, GPL-3.0-or-later.
 * Legacy switches are inputs only. Do not infer a Toolbox feature solely from
 * the board name or from the presence of a connector/receiver. */
#pragma once

#define RF_CAP_S11 1
#if defined(DT_F1_S21) || defined(DT_FV3_TOOLBOX) || defined(DT_FV2D_TOOLBOX) || defined(NANOVNA_F303)
#define RF_CAP_S21_VECTOR 1
#else
#define RF_CAP_S21_VECTOR 0
#endif
#if defined(DT_F1_S21) || defined(DT_FV3_TOOLBOX) || defined(DT_FV2D_TOOLBOX)
#define RF_CAP_TOOLBOX_S21 1
#define RF_CAP_S21_STORAGE 1 /* independent Toolbox S21 record */
#else
#define RF_CAP_TOOLBOX_S21 0
#define RF_CAP_S21_STORAGE 0
#endif
#if (defined(DT_F1_FILTER) || defined(DT_FV3_TOOLBOX) || defined(DT_FV2D_TOOLBOX)) && RF_CAP_TOOLBOX_S21
#define RF_CAP_FILTER_UI 1
#else
#define RF_CAP_FILTER_UI 0
#endif
#if defined(DT_F1_TDR) || defined(DT_FV3_TOOLBOX) || defined(DT_FV2D_TOOLBOX)
#define RF_CAP_TDR_UI 1
#else
#define RF_CAP_TDR_UI 0
#endif
#if (defined(DT_F1_USB) || defined(DT_FV2D_TOOLBOX)) && RF_CAP_TOOLBOX_S21
#define RF_CAP_PC_LINK 1
#else
#define RF_CAP_PC_LINK 0
#endif
#if defined(DT_F1_USB) || defined(DT_FV2D_TOOLBOX) || defined(NANOVNA_F303)
#define RF_CAP_USB_CDC 1
#else
#define RF_CAP_USB_CDC 0
#endif
/* Existing calibration storage, not a certification of address safety. */
#define RF_CAP_S11_STORAGE 1
#if RF_CAP_TOOLBOX_S21 || RF_CAP_TDR_UI
#define RF_CAP_CHART_POINTS 201
#else
#define RF_CAP_CHART_POINTS 101
#endif

/* Atomic local acquisitions and explicit SOL failure propagation. */
#if defined(DT_FV3_TOOLBOX) || defined(DT_FV2D_TOOLBOX)
#define RF_CAP_ATOMIC_S11 1
#else
#define RF_CAP_ATOMIC_S11 0
#endif
