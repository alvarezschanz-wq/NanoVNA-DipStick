# DipStick-F RF Toolbox — User manual

**Firmware v0.4.0 · Original NanoVNA-F (first generation, STM32F103VE)**

Independent build maintained by LU1WBA. Report issues in the [RF Toolbox fork](https://github.com/alvarezschanz-wq/NanoVNA-DipStick/issues).

[Español](USER-MANUAL.es.md) · [Project](README.md) · [Build and installation](BUILD.md) · [Validation and limits](VALIDATION.md)

This manual explains the added tools, from connection and calibration to measurement and interpretation. It is intended for first-time users as well as radio amateurs and RF technicians. All instrument screenshots in this manual are **simulated examples rendered by the native firmware simulator**, with synthetic RF data. They are not photographs, accuracy specifications or measured hardware results. Actual hardware photographs are in the project README. Unchanged measurement screens retain earlier simulator illustrations; new menu, unit and calibration-state screenshots are rendered from RC4. Metric examples assume Settings → Units = Metric.

## Contents

1. [Getting started](#1-getting-started)
2. [Controls and navigation](#2-controls-and-navigation)
3. [Calibration and storage](#3-calibration-and-storage)
4. [Transmission S21](#4-transmission-s21)
5. [PC Link (USB)](#5-pc-link-usb)
6. [Universal Filter Check](#6-universal-filter-check)
7. [Graphical TDR](#7-graphical-tdr)
8. [Practical measurement examples](#8-practical-measurement-examples)
9. [Troubleshooting](#9-troubleshooting)
10. [Limits and support](#10-limits-and-support)

## 1. Getting started

RF Toolbox adds forward vector transmission measurements, USB computer-assisted measurements, automatic filter characterization and graphical distance-domain reflection analysis. The original DipStick tools (Antenna Check, Multi-band Scan, Tune Mode, SWR Chart, Cable Check, Smith Chart, R + jX Chart and Coax Test) remain available. Their detailed operation is outside the scope of this manual; see the [original documentation](README-UPSTREAM.md).

**Compatibility:** only the original NanoVNA-F v1 with STM32F103VE. Do not install this firmware on the F V2/V3, H or H4. Read [BUILD.md](BUILD.md) before installing or updating.

### Connections and precautions

| Item | Purpose |
|---|---|
| PORT 1 (CH0) | RF stimulus and reflection measurement (S11); connect the cable here for TDR. |
| PORT 2 (CH1) | Receives the transmitted stimulus for S21. |
| Touch display | Menu entries, on-screen keys, numeric keypad and graph marker. |
| Three hardware controls | Directional controls and middle button; firmware treats these as a jog/selection control. |
| USB data connection | PC Link communication with NanoVNA Saver or a serial client. |

Use suitable 50 Ω calibration standards and adapters. Disconnect transmitters, powered equipment, DC bias and other external RF sources before connecting a DUT (device under test). Never connect an active transmitter directly to either port. Do not assume an input power or DC rating; consult the instrument's hardware documentation. Use stable power during calibration saves. Keep a known-good firmware and, if possible using a validated method, a calibration backup.

| Task | Choose |
|---|---|
| Antenna impedance, SWR or return loss | Original S11 tools |
| Gain/loss and phase of a passive two-port network | Transmission S21 |
| Frequency response analysis on a computer | PC Link (USB) |
| Cutoff, bandwidth, rejection or filter shape | Filter Check |
| Location of reflections in a coaxial cable | TDR Analyzer |

<img src="doc/rf-toolbox/manual/about-v040.png" width="220" alt="v0.4.0 About (simulator)">

The release About screen retains original author and license credits, version and battery diagnostics; promotional QR codes are not displayed.

## 2. Controls and navigation

The interface is organized as menus and full-screen measurement tools. From the main menu, open **RF Toolbox** for Transmission S21, PC Link and TDR Analyzer; Filter Check is inside Transmission S21. Each tool has its own on-screen keys at the bottom. Read the labels rather than assuming their physical order is the same everywhere.

| Main menu | RF Toolbox menu |
|:---:|:---:|
| <img src="doc/rf-toolbox/manual/main-menu-rc4.png" width="240" alt="Simulated main menu"> | <img src="doc/rf-toolbox/manual/rf-toolbox-rc4.png" width="240" alt="Simulated RF Toolbox menu"> |

| Action | Touch screen | Hardware controls |
|---|---|---|
| Select a row | Tap the row; it opens or changes immediately. | Move the highlight with directional keys; press middle. |
| Move in a menu | `UP` / `DOWN` where shown. | Directional keys; hold to repeat in supported views. |
| Go back | `BACK`, `MENU` or `SETUP` as displayed. | Hold middle in normal UI views. |
| Change display/page | `PHASE`, `MAG`, `RESULTS`, `WIDTHS`, `DETAIL`, `GRAPH` or `VIEW`. | Short middle press on that measurement screen. |
| Move marker | Tap the graph or its arrow keys. | Directional keys; hold for repeated movement. |
| Read contextual help | Tap the left part of the title/status area in supported UI screens. | Use the touch display. |

The direction of the physical controls follows screen orientation and **Settings → Jog direction**. Numeric frequency entry is a touch keypad; a short middle press accepts a frequency in MHz. PC Link is a special modal screen: use the hardware middle button to exit, not the normal touch navigation. During synchronous calibration or TDR acquisition, allow the current operation to finish.

The status bar includes battery and calibration information. BAT4 battery detection runs only at startup; the display uses a smoothed voltage estimate, while Settings → About shows instantaneous BAT RAW, x2/x11.1 divider and PA15, PC0, VDDA, ADC and REF. A missing valid reading is shown as `--%`. Allow about 45–60 seconds after connecting or removing USB for the percentage to settle; it is not a precise state-of-charge measurement. Do not modify hardware based on these diagnostics. `CAL OK` indicates a suitable calibration is available for the current context; it is not an accuracy guarantee. `NO CAL` / `RAW` means the relevant correction is unavailable or disabled. S11, S21 and TDR use different calibration criteria.

### 2.1 Global units and consistent navigation

In **Settings → Units → CHANGE**, choose Metric (m) or Imperial (ft). The preference survives power cycles. Cable Check, Coax Test, the loss table (dB/100 m or dB/100 ft) and TDR use it. Local M/FT switches are removed; Cable Check retains a secondary equivalent length. Coax Test preserves the physical entered length across conversions; STEP follows the selected unit (physical maximum 999.9 m). Changing units does not require recalibration. TDR calculations remain in SI. BACK/MENU is at the right; PC Link exits via the physical middle button.

| Settings — Metric | Settings — Imperial | TDR in feet |
|:---:|:---:|:---:|
| <img src="doc/rf-toolbox/manual/settings-metric-rc4.png" width="210" alt="Metric"> | <img src="doc/rf-toolbox/manual/settings-imperial-rc4.png" width="210" alt="Imperial"> | <img src="doc/rf-toolbox/manual/tdr-ft-rc4.png" width="210" alt="TDR in feet"> |

In Antenna Check and Tune Mode, STARTER and NO CAL are muted rough readings without GOOD/OK/HIGH verdicts, ratings or trim advice. Tune Mode disables correction outside saved SOL coverage and reloads it upon returning to a covered frequency. In Calibrate, the banner follows the selected preset; row colors identify saved SOL availability. BAND ONLY identifies a dedicated band calibration. Cancelling SOL with BACK restores the prior grid and matching saved SOL without Flash writes; if restoration fails, correction stays disabled. Slot allocation is unchanged.

| NO CAL | STARTER | Calibrate |
|:---:|:---:|:---:|
| <img src="doc/rf-toolbox/manual/antenna-nocal-rc4.png" width="210" alt="NO CAL"> | <img src="doc/rf-toolbox/manual/antenna-starter-rc4.png" width="210" alt="STARTER"> | <img src="doc/rf-toolbox/manual/sol-presets-rc4.png" width="210" alt="SOL states"> |

## 3. Calibration and storage

### 3.1 Which calibration do I need?

| Tool | Calibration |
|---|---|
| S11 / original tools | OPEN, SHORT, LOAD (SOL) on PORT 1 for the required frequency range. |
| S21 and Filter Check | Two-port ISOLATION and THRU using the selected S21 slot and frequency grid. |
| PC Link (default RAW) | Calibration performed in the PC application. |
| PC Link (`cal on`) | Active full S11 SOL and selected S21 record, both covering the complete requested sweep. |
| TDR | Saved, user-performed SOL on the exact supported preset grids. A starter calibration or arbitrary narrow-band SOL is insufficient. |

A calibration defines the reference plane. Include all adapters/cables that are to remain between the instrument and DUT when calibrating. Avoid moving or changing the connections after calibration; repeat calibration if they change. The nominal reference impedance is 50 Ω for the new tools; the original 75 Ω setting does not change the S21 model.

### 3.2 SOL presets and S21 slots

Open **Main Menu → Calibrate**. Select a preset; `START` begins the SOL wizard. The preset selects both range and destination automatically; it is not a general-purpose file selector.

| SOL preset / menu label | Frequency range | Internal slot | S21 menu number for the same storage area |
|---|---|---:|---:|
| HF all bands | 1.5–31 MHz | 0 | 1 |
| VHF / UHF | 45–475 MHz | 1 | 2 |
| LoRa / 33cm | 800–1000 MHz | 2 | 3 |
| 1 to 1.3 GHz | 1000–1300 MHz | 3 | 4 |
| TDR ULTRA (slot 4) or This band only | 45–1300 MHz or current band | 4 | 5 |

**Important:** the S21 screen numbers its five slots 1–5, whereas the TDR ULTRA label uses internal zero-based numbering (`slot 4`). S11 and S21 records are logically separate and may have different grids, but share physical flash storage. Normal saves preserve the other valid record; a failed or interrupted flash write can invalidate either one. A new calibration replaces the corresponding record in the chosen slot. Do not power off during a write. Use an unused slot when learning S21.

| SOL preset selection | First SOL step |
|:---:|:---:|
| <img src="doc/rf-toolbox/manual/sol-presets-rc4.png" width="240" alt="Simulated calibration presets"> | <img src="doc/rf-toolbox/manual/sol-open.png" width="240" alt="Simulated OPEN calibration"> |

### 3.3 Performing SOL

1. Choose the desired preset. Use **HF all bands** and **VHF / UHF** for normal TDR operation. The wizard uses 201 points for these presets.
2. Attach the OPEN standard at the PORT 1 reference plane, then press `MEASURE`. Wait until the next step is displayed.
3. Replace OPEN with SHORT; press `MEASURE`. Repeat with the 50 Ω LOAD.
4. If a warning appears, check the standard and connection. Use `MEASURE AGAIN` or `REDO OPEN` as appropriate; do not routinely use `IGNORE`.
5. After the final valid step the firmware calculates and saves the calibration. Check the completion screen for a save error; `REDO` repeats the wizard. Return using `MENU`.
6. Verify with a known independent load where possible. A good save does not prove that the standards or reference plane were correct.

For the optional wideband TDR calibration, see [section 7.5](#75-optional-ultra-view). S21 calibration is performed in its own menu, as described next.

## 4. Transmission S21

### 4.1 What it measures

S21 is the complex forward transmission coefficient from PORT 1 to PORT 2. The magnitude in dB is `20 log10(|S21|)` and phase is displayed in degrees. For a well-matched passive attenuator, −10 dB corresponds to 10 dB insertion loss. This instrument does not measure reverse S12 or output reflection S22. For a safe passive DUT, physically reversing it can give a forward measurement in the opposite direction; recalibrate as required for the new connection.

Connection: `PORT 1 ── DUT ── PORT 2`. Use a short, suitable THRU reference and the same adapters for calibration and measurement. Do not connect a live amplifier or transmitter without appropriate isolation and input protection.

### 4.2 Configure the sweep

From **Main Menu → RF Toolbox → Transmission S21**, open `S21 SETUP`.

| Setup | Frequency keypad |
|:---:|:---:|
| <img src="doc/rf-toolbox/manual/s21-setup.png" width="240" alt="Simulated S21 setup"> | <img src="doc/rf-toolbox/manual/s21-keypad.png" width="240" alt="Simulated S21 Start keypad"> |

| Field | Operation |
|---|---|
| `Start` / `Stop` | Open the keypad, type the number using a decimal point, then tap `kHz` or `MHz` to accept. `BACK` cancels; backspace deletes the last digit. Valid range: 50 kHz–1300 MHz, Start < Stop. |
| `Points` | Each selection cycles 21 → 51 → 101 → 201 → 21. More points improve frequency sampling but require longer sweeps. |
| `Cal slot` | Cycles 1–5. Select the record to use or replace. |
| `Recall range` | `Saved` restores the selected record's Start, Stop and Points. `Empty` indicates no valid S21 record. |
| `Calibrate S21` | `OK` indicates a saved record covers the span; `Needed` indicates otherwise. Opens calibration. |
| `Live chart` | Opens continuous S21 magnitude/phase measurement. |
| `Filter Check` / `Filter type` | Opens and configures the filter analyzer (section 6). |

When both new endpoints lie above the current span, enter Stop first. When both lie below it, enter Start first. Example: for 4.431–4.433 MHz, type `4.431` then `MHz` in Start, and `4.433` then `MHz` in Stop, in an order that keeps Start below Stop. For N points the nominal frequency interval is `(Stop − Start)/(N − 1)`; actual instrument frequencies are integer Hz. For narrow filters choose 201 points and a span covering both skirts.

### 4.3 Two-step transmission calibration

Select the final sweep range, point count and slot, then choose `Calibrate S21`.

| Step 1 — ISOLATION | Step 2 — THRU |
|:---:|:---:|
| <img src="doc/rf-toolbox/manual/s21-isolation.png" width="240" alt="Simulated ISOLATION wizard with two independent loads"> | <img src="doc/rf-toolbox/manual/s21-thru.png" width="240" alt="Simulated THRU wizard with ports connected"> |

1. **ISOLATION:** terminate PORT 1 and PORT 2 separately with two suitable 50 Ω loads. Do not connect them together. Press `MEASURE` or short middle. Wait for `DONE` and the next step.
2. **THRU:** remove both loads. Connect PORT 1 to PORT 2 through the reference THRU path. Press `MEASURE` again. Keep that reference arrangement stable.
3. When both acquisitions are valid, the firmware saves and verifies the selected S21 record. `Saved and verified` and two completed steps indicate success. Tap `CHART` or press middle to start the live plot; use `BACK` to return to setup.
4. Check the THRU itself before inserting the DUT: magnitude should be near 0 dB and phase near 0° relative to the calibration. Test an independent known attenuator if available. If incorrect, inspect connections and recalibrate.

`BACK` before successful THRU does not commit the new record. A weak THRU triggers `Weak THRU: check cable / loads`; correct the connection and repeat THRU. If `Flash save failed. Retry THRU.` appears, repeat only with stable power; verify the stored record after reboot if the failure persists.

The instrument corrects `S21 = (M − I)/(T − I)`, where M is the measured complex response, I the isolation and T the THRU. This is a forward tracking/isolation correction, not full 12-term two-port SOLT. It does not fully remove source/load mismatch. Exact-grid calibration is preferred. In-range interpolation is supported, but interpolation across 270/540/810 MHz gain transitions may be rejected; recalibrate on the actual grid. There is no extrapolation outside the saved span.

### 4.4 Live chart and marker

Connect the DUT in place of the THRU. Open `Live chart` if not already measuring. The trace updates on completed sweeps.

| S21 LOGMAG | S21 PHASE | Uncalibrated (RAW) |
|:---:|:---:|:---:|
| <img src="doc/rf-toolbox/manual/s21-logmag.png" width="200" alt="Simulated calibrated log magnitude"> | <img src="doc/rf-toolbox/manual/s21-phase.png" width="200" alt="Simulated calibrated phase"> | <img src="doc/rf-toolbox/manual/s21-raw.png" width="200" alt="Simulated raw transmission"> |

The simulated calibrated example is a constant complex response, approximately −5.1 dB and −26.6°, not a measured filter trace. The top area shows marker frequency and selected quantity; the other quantity is also displayed beneath it. Magnitude and phase use the same S21 data.

| Key | Action |
|---|---|
| `PHASE` / `MAG` | Toggle phase/magnitude (short middle also toggles). |
| Arrow keys / tap chart | Move the marker to a sampled frequency. |
| `SETUP` | Return to S21 setup; long middle also returns. |

Phase is wrapped at ±180°. The renderer omits artificial connecting lines at discontinuities; if `Too many phase wraps: narrow span` appears, reduce the span and recalibrate. RAW is useful for a preliminary shape check only; do not report RAW values as calibrated insertion loss. The numerical floor of −160 dB is not a specification of dynamic range. No group-delay or reverse-parameter measurement is provided by the local S21 chart.

## 5. PC Link (USB)

### 5.1 Connect and measure with NanoVNA Saver

PC Link temporarily gives the computer control of sweep frequency and data acquisition. No autonomous local sweeps or flash writes occur in this mode. S11 and S21 are acquired sequentially on the same requested frequency grid; they are not simultaneous.

<img src="doc/rf-toolbox/manual/pc-link.png" width="240" alt="Simulated PC Link screen">

1. If using instrument-side correction, select the S21 slot and ensure the desired SOL is active before opening PC Link. For normal use with Saver, leave correction to the PC.
2. Open **RF Toolbox → PC Link (USB)**. Connect a USB **data** cable to the PC. The display shows connection and exit instructions; the normal local UI is suspended.
3. Start NanoVNA Saver, select the new serial port (COM on Windows; typically a CDC ACM device on Linux) and connect. Saver 0.7.3 was functionally tested; other versions may differ.
4. Enter the desired sweep Start/Stop in Saver, within 50 kHz–1300 MHz. Start a single sweep. The device accepts 2–201 points per segment; Saver can combine multiple segments (10 and 20 segments have been tested). More segments increase acquisition time.
5. For calibrated measurements, use Saver's calibration workflow with the appropriate standards and reference planes; follow its own UI documentation. Configure the plots for S11 and/or S21 and save/export using Saver's supported features. Repeat calibration if changing the sweep or connection requires it.
6. For continuous measurements use Saver's continuous sweep option. Stop acquisition before disconnecting. Disconnect in Saver, unplug USB, then press the **physical middle button** to return to RF Toolbox. Simply unplugging the cable does not exit the modal screen. No reboot is required in normal operation.
The same PC Link 0.3.0 protocol supports [DipDesk RF Toolbox RC1](https://github.com/alvarezschanz-wq/DipDesk) with host correction. Stop acquisition, click DISCONNECT, unplug USB and press the hardware middle key. The RC5 recovery integrated in v0.4.0 discards remote samples and restarts only the RF subsystem on exit; local calibration records are not altered. Allow the RF Toolbox menu to return before starting a local sweep. If "RF restart failed" appears, record it, retry PC Link or reboot; report the sequence.


### 5.2 Choose exactly one correction strategy

| Strategy | PC Link setting | PC application |
|---|---|---|
| Recommended: host correction | Default `cal off` (RAW); resets to RAW on entry or USB reset. | Calibrate and apply correction in Saver. |
| Instrument correction (advanced) | `cal on` through a serial client. Requires active non-starter SOL and selected S21 slot both covering the requested range. | Do not apply another correction. |

Avoid double correction. `cal on` is a protocol command, not a separate touchscreen menu. A USB reset restores RAW, so verify the state before relying on device correction. For advanced PC software development, use a single serial client at a time; closing or switching applications may reset the connection. An active local SOL does not automatically correct a RAW PC Link scan.

> **Saver 0.6.8/0.7.3:** [issue #866](https://github.com/NanoVNA-Saver/nanovna-saver/issues/866), reported by N2EME. Valid complex zero calibration readings can silently disable host-side S21 correction. Verify a fresh THROUGH near 0 dB and an independent attenuator after calibrating. The reporter's local patch passed Windows/USB tests; upstream integration is not assumed. Do not replace genuine zeros or apply double correction. Standalone calibrated S21 is an alternative.

### 5.3 Serial diagnostics (optional)

Send ASCII commands with CR or LF, waiting for the `ch> ` prompt. Use a terminal only when Saver is disconnected. A small test sequence is:

```text
ping
cal
scan 4431000 4433000 101
frequencies
data 0
data 1
```

| Command | Meaning |
|---|---|
| `ping` / `help` / `version` / `info` | Connection check and protocol/device information. Protocol identifiers are not the public release number. |
| `scan start stop points` | Acquire both channels; frequency arguments are integer Hz, 2–201 points, strictly increasing grid. Wait for the prompt. |
| `frequencies` | One frequency per line for the current grid. |
| `data 0` / `data 1` | Real and imaginary components of S11 / S21 after a complete successful scan. |
| `cal`, `cal off`, `cal on` | Query or select correction mode; does not write calibration. |

`ERR: no complete scan` requires a successful scan before requesting data. A calibration or RF error discards the failed scan. Commands for remote flash saving, calibration acquisition, screenshot capture or bandwidth adjustment are not provided. See the [NanoVNA Saver project](https://github.com/NanoVNA-Saver/nanovna-saver) for application-specific operation.

## 6. Universal Filter Check

### 6.1 Purpose and setup

Filter Check analyzes the measured forward transmission magnitude to obtain filter characteristics without manual marker arithmetic. It uses the S21 setup and its calibration, not the S11 SOL. Open **RF Toolbox → Transmission S21** to reach S21 SETUP. Select `Filter type`, then open `Filter Check` from that screen.

<img src="doc/rf-toolbox/manual/filter-setup.png" width="240" alt="Simulated filter setup with AUTO selected">

1. Connect and calibrate S21 as in section 4. For a narrow filter, use a preliminary wider sweep to locate the response, then select a span that includes both relevant transitions and recalibrate with 201 points.
2. Select `Filter type` to cycle `AUTO → LPF → HPF → BPF → BRF → AUTO`.
3. Select the `Filter Check` row to open the graph. Selecting only the type does not start measurement. The graph updates with completed sweeps.
4. If `AUTO unclear. Select type.` appears, adjust the span or select the known type. Manual selection does not invent missing crossings.

| Type | Response shape required within the measured span |
|---|---|
| LPF — low-pass | Passband at low end, stopband at high end. |
| HPF — high-pass | Stopband at low end, passband at high end. |
| BPF — band-pass | Single passband between two stopband regions. |
| BRF — band-reject / notch | Two passbands surrounding one rejected region. |
| AUTO | Classifies the observed shape conservatively, not the circuit topology. It requires adequate samples, contrast and endpoint margin. |

| LPF | HPF | BPF | BRF |
|:---:|:---:|:---:|:---:|
| <img src="doc/rf-toolbox/manual/filter-lpf-graph.png" width="180" alt="Simulated LPF"> | <img src="doc/rf-toolbox/manual/filter-hpf-graph.png" width="180" alt="Simulated HPF"> | <img src="doc/rf-toolbox/manual/filter-bpf-graph.png" width="180" alt="Simulated BPF"> | <img src="doc/rf-toolbox/manual/filter-brf-graph.png" width="180" alt="Simulated BRF"> |

These are synthetic responses on the same example grid; the frequencies do not describe actual LPF/HPF hardware.

### 6.2 Navigate the result pages

The graph shows the sampled S21 trace, frequency marker, relative −3 dB threshold and shaded region if valid. For BRF the shaded region is the rejection band; otherwise it is the passband portion within the sweep. Arrow keys or a graph tap move the marker.

| Graph | Summary | Widths / Cuts | Detail |
|:---:|:---:|:---:|:---:|
| <img src="doc/rf-toolbox/manual/filter-bpf-graph.png" width="180" alt="BPF graph"> | <img src="doc/rf-toolbox/manual/filter-bpf-page2.png" width="180" alt="BPF summary"> | <img src="doc/rf-toolbox/manual/filter-bpf-page3.png" width="180" alt="BPF bandwidths"> | <img src="doc/rf-toolbox/manual/filter-bpf-page4.png" width="180" alt="BPF details"> |

Tap `RESULTS → WIDTHS → DETAIL → GRAPH` to cycle, or press the physical middle button for each step. `SETUP` returns to the S21 setup from any page. The marker is moved only on the graph, not on result tables. The same live data drives all pages; they can update as sweeps complete, so keep the DUT and connections unchanged when recording multiple pages.

### 6.3 Understand every result

The analyzer uses the highest observed S21 as reference for LPF/HPF/BPF; BRF uses the weaker of the two observed passband maxima on either side of the notch. A −3 dB cutoff is therefore 3 dB below that reference, not necessarily an absolute −3 dB on the plot. Crossings are interpolated between adjacent measured points; no extrapolation is performed. Multiple or missing crossings can make a result invalid.

| Display field | Interpretation |
|---|---|
| Peak freq / Peak S21 | Frequency and dB level of the strongest sampled transmission. |
| Min S21 / Notch freq | Lowest sampled transmission; notch frequency reported when a valid BRF region exists. |
| Insertion loss / Best ins. loss | Negative of the peak S21 in dB, only when S21 is calibrated. A passive DUT normally gives a positive loss. |
| Ref. S21 | Observed reference level used for relative thresholds. |
| Cutoff −3 dB / Cut −X dB | LPF/HPF crossing at the stated attenuation relative to reference. |
| Low / High −3 dB | Lower and upper crossing frequencies for BPF/BRF. |
| Center −3 dB | Arithmetic midpoint `(f_low + f_high)/2`; not necessarily peak or notch frequency. |
| BW −3/−6/−20/−40/−60 dB | BPF passband width or BRF rejection width at the corresponding level; valid only when both crossings exist. |
| Loaded Q eq. / Notch Q eq. | Equivalent `center/BW_3dB`, rounded to an integer; needs sufficient sampled points. Not unloaded resonator Q. |
| Shape 60/6 | BPF only: `BW_60dB/BW_6dB`; near 1 indicates steeper skirts. |
| Notch depth / Rel. rejection | Difference between reference and minimum sampled level. Not absolute instrument rejection/dynamic range. |
| Ripple (80%) / Ripple low/high | Peak-to-peak variation over inner 80% of the observed passband region(s), excluding edge portions; at least three samples needed. |
| Low/High dB/dec, dB/oct | Average slope magnitude between the −3 and −20 dB crossings, in dB per decade/octave. Missing or inapplicable flank is N/A. |

`N/A` is a meaningful result, not a zero. It may indicate an insufficient span, insufficient points, multiple crossings, numerical floor or uncalibrated insertion loss. Deep clipping at `Floor -160 dB` is numerical, not a measured rejection floor. For BRF the width can decrease at deeper thresholds; do not interpret it as BPF bandwidth.

**Worked simulated example:** the BPF summary above shows a peak and center of 4,432,000 Hz, peak S21 of −10.00 dB, insertion loss of 10.00 dB, and −3 dB bandwidth of 80 Hz. The relative −3 dB threshold is −13 dB; the equivalent Q is 4,432,000/80 = 55,400. These are synthetic values illustrating the interpretation, not measured CW filter specifications.

### 6.4 Result screen reference for other filter types

| Type | Summary | Cuts / widths | Detail |
|---|:---:|:---:|:---:|
| LPF | <img src="doc/rf-toolbox/manual/filter-lpf-page2.png" width="160"> | <img src="doc/rf-toolbox/manual/filter-lpf-page3.png" width="160"> | <img src="doc/rf-toolbox/manual/filter-lpf-page4.png" width="160"> |
| HPF | <img src="doc/rf-toolbox/manual/filter-hpf-page2.png" width="160"> | <img src="doc/rf-toolbox/manual/filter-hpf-page3.png" width="160"> | <img src="doc/rf-toolbox/manual/filter-hpf-page4.png" width="160"> |
| BRF | <img src="doc/rf-toolbox/manual/filter-brf-page2.png" width="160"> | <img src="doc/rf-toolbox/manual/filter-brf-page3.png" width="160"> | <img src="doc/rf-toolbox/manual/filter-brf-page4.png" width="160"> |

## 7. Graphical TDR

### 7.1 What TDR shows

The graphical time-domain reflectometry tool transforms uniformly sampled complex S11 into a bandpass impulse-magnitude response versus distance. It helps locate reflecting discontinuities such as a connector, impedance change, open or short. It is not a direct impedance-versus-distance step TDR, and it cannot distinguish an open from a short based on magnitude alone.

The horizontal axis is distance along the cable in metres or feet, calculated from the round-trip propagation delay using `distance = c × VF × delay / 2`. VF is the cable velocity factor, a fraction of the speed of light. A wrong VF scales the distance proportionally. The vertical axis is normalized impulse magnitude in dB, not a local SWR or impedance value.

### 7.2 Prepare the instrument and cable

1. Save user SOL for **HF all bands** and **VHF / UHF** (section 3). No calibration interpolation or starter records are used by TDR. At least one compatible saved grid is needed. Two provide a useful cross-check.
2. Disconnect the cable from energized equipment at both ends. Connect the near end to PORT 1 at the calibrated reference plane. Leave the far end in a known condition if measuring a known cable; a matched load may give little visible end reflection.
3. Open **RF Toolbox → TDR Analyzer**. The setup screen is titled `TDR CHECK`. Read `HF OK`, `VHF OK`, `ULTRA OK` or missing/optional status; these refer to available saved calibrations, not cable health.

| TDR CHECK | Coax selector | Custom VF keypad |
|:---:|:---:|:---:|
| <img src="doc/rf-toolbox/manual/tdr-setup.png" width="220" alt="Simulated TDR setup"> | <img src="doc/rf-toolbox/manual/tdr-coax.png" width="220" alt="Simulated coax selection"> | <img src="doc/rf-toolbox/manual/tdr-vf.png" width="220" alt="Simulated VF keypad"> |

| Key | Action |
|---|---|
| `COAX` | Open the list, tap the cable or highlight it and `SELECT` / middle. The preset supplies VF; check against the actual cable datasheet. |
| `CUSTOM` | Enter two digits (e.g. `66` means 0.66). Allowed range 0.30–0.99. Tap `OK` to store, `CANCEL` to leave unchanged; backspace corrects entry. |
| `MEASURE` | Start the calibrated acquisitions, or remain in setup if none are valid. Middle also starts in normal setup. |
| `BACK` | Return to RF Toolbox. |

Cable library defaults: RG-58 0.66, RG-8X 0.78, RG-213 0.66, LMR-240 0.84, LMR-400 0.85, RG-174 0.66, RG-316 0.69, RG-6 0.85, RG-59 0.66. Actual VF varies by manufacturer and construction.

The cable/VF selection is shared with Cable Check and can be saved as configuration. TDR uses the global unit setting in Settings → Units for distance, resolution, full and zoom axes. Measurement itself does not write calibration or store traces in flash.

### 7.3 Auto Range and the views

The instrument automatically acquires the compatible saved grids, restores the prior active S11 properties after each sweep, and caches valid results in RAM. There is no Start/Stop frequency setting in TDR. The initial view is selected by a conservative comparison of HF and VHF responses; it is not a cable-length estimate or alias detector. A single valid band can still be displayed; a missing or failed band is skipped.

| View | Required SOL | Span | Nominal resolution | Displayed range |
|---|---|---|---:|---:|
| OVERVIEW | HF (slot 0) | 1.5–31 MHz | 3.35 m | 335.36 m |
| DETAIL | VHF/UHF (slot 1) | 45–475 MHz | 0.23 m | 23.01 m |
| ULTRA (optional) | Wide SOL (slot 4) | 45–1300 MHz | 0.079 m | 7.88 m |

Numbers use VF 0.66, 201 calibration points. The nominal resolution is `c × VF/(2 × span)` and displayed range is `c × VF/(4 × frequency step)`; the latter is half the periodic distance. The graph always has 201 displayed samples. Display spacing is not actual spatial resolving ability; the Hann window broadens peaks, losses and hardware effects further limit useful reach and resolution. A wider span improves nominal resolution but decreases range for the same number of points.

| OVERVIEW — 10 m example | DETAIL — 10 m example | OVERVIEW — 100 m example |
|:---:|:---:|:---:|
| <img src="doc/rf-toolbox/manual/tdr-overview-short.png" width="215" alt="Simulated 10m cable overview"> | <img src="doc/rf-toolbox/manual/tdr-detail.png" width="215" alt="Simulated 10m cable detail"> | <img src="doc/rf-toolbox/manual/tdr-overview-long.png" width="215" alt="Simulated 100m cable overview"> |

The 10 m examples are the same simulated cable seen on two different distance scales. The 100 m example is a separate synthetic cable; do not expect the DETAIL view to cover that distance unambiguously. The marker can be moved by the operator; peak estimation does not guarantee the true cable length.

### 7.4 Read the graph and navigate

| Display / key | Meaning |
|---|---|
| `DISTANCE` | Position of the marker along the cable. Initially placed at the strongest sampled reflection of each view, not necessarily the cable end. |
| `DISTANCE~` | Valid local parabolic peak estimate; three decimals do not imply millimetre accuracy. |
| `IMPULSE dB` | Impulse magnitude at the marker. Stronger reflects more; loss and multiple reflections complicate quantitative interpretation. |
| `VF`, `Res~`, right endpoint | Selected velocity factor, nominal spatial resolution and displayed distance limit. |
| `PEAK` | Find the strongest sampled maximum in the current view/window. |
| `ZOOM` | Local expansion around marker; see 7.6. |
| `<` / `>` (zoom), graph tap or hardware directional keys | Move marker. |
| `VIEW` | Cycle through available cached bands without new RF acquisition. Short middle also cycles. If only one band is valid, VIEW is replaced by SCAN. |
| `SCAN` | Reacquire all available bands, replacing previous snapshots. Use this on-screen key to measure again even if only one view is available. |
| `BACK` | From zoom restore full view without RF; from full view return to TDR CHECK. Long middle also returns. |

Always compare OVERVIEW before interpreting a short-range peak. A reflection beyond DETAIL/ULTRA range can alias into the view. Launch reflections near zero can mask short cables. A matched cable may have no visible far-end reflection, so absence of a peak is not proof that the cable is good or ends there. A lossy cable can make distant faults invisible. Use known cable lengths and independent checks to establish confidence. Changing cable or VF requires a fresh measurement; re-entering the tool clears the old snapshots.

### 7.5 Optional ULTRA view

This is an experimental short-distance view, not required for ordinary TDR operation. It needs its own user SOL spanning **45–1300 MHz**. Only use it with suitable standards, a known verification load and awareness of the increased risk of high-frequency errors and aliasing. No guaranteed centimetre-level accuracy is implied.

1. Open **Main Menu → Calibrate → TDR ULTRA (slot 4)**. Press `START`.
2. If slot 4 contains a different SOL (`This band only`), the wizard warns and requires `CONFIRM`. Use `MENU` to cancel if that calibration must be retained. The reverse replacement also requires confirmation. Other SOL presets use distinct slots.
3. Perform OPEN/SHORT/LOAD as in section 3. After saving, return to TDR CHECK and verify `ULTRA OK`.
4. Press `MEASURE`. If other calibrated bands succeed, the initial view remains OVERVIEW or DETAIL; use `VIEW` to access ULTRA. If ULTRA is the only valid view, it is displayed directly.

| Shared slot warning | ULTRA — 5 m simulated cable |
|:---:|:---:|
| <img src="doc/rf-toolbox/manual/sol-conflict.png" width="230" alt="Simulated shared slot confirmation"> | <img src="doc/rf-toolbox/manual/tdr-ultra.png" width="230" alt="Simulated ultra view of 5m cable"> |

### 7.6 Peak estimation and mathematical zoom

Choose a suitable view and compare OVERVIEW to check for folded echoes. `PEAK` selects the strongest sampled maximum; select another echo by tapping the graph or moving the hardware keys. `DISTANCE~` indicates a valid local parabolic estimate in dB.

Press `ZOOM`: only the selected band is acquired again with its exact SOL, then the response is evaluated over four nominal resolutions. Press again for a window of one nominal resolution without new RF acquisition; further presses recenter that minimum window. Vertical scale is automatic: compare numerical dB readings, not apparent heights across scales. In zoom, `PEAK` finds the window maximum, `<`/`>` move the marker and `BACK` restores the full view from the same spectrum. Return to full view before switching bands or SCAN. Keep the DUT unchanged. On `Zoom failed - retry`, check connections/calibration and retry; the prior curve is retained.

| Full view | Zoom 1 | Zoom 2 |
|:---:|:---:|:---:|
| <img src="doc/rf-toolbox/manual/tdr-rc3-full.png" width="210" alt="Simulated full view"> | <img src="doc/rf-toolbox/manual/tdr-rc3-zoom1.png" width="210" alt="Simulated zoom 1"> | <img src="doc/rf-toolbox/manual/tdr-rc3-zoom2.png" width="210" alt="Simulated zoom 2"> |

Synthetic 1.04 m example. At VF 0.66, ULTRA and 201 display samples, Zoom 2 has about 0.394 mm evaluation spacing, **not** physical resolution or accuracy. Nominal resolution remains 7.88 cm and the Hann window broadens the impulse. Multiple reflections, dispersion, loss and VF limit localization.

In an exp3 test of 4.65 m RG-58, end echoes were about −8.6 dB open, −9.5 dB shorted and −22 dB with a 50 Ω load. A real load may leave a residual reflection. These are impulse magnitudes, not point-frequency return loss. Ideal open and short have equal magnitude and opposite phase; this display cannot distinguish them unambiguously. See [photos and validation](verification/rc03/exp3-hardware.md).

## 8. Practical measurement examples

### A. Narrow CW band-pass filter

Start with a known passive filter around 4.432 MHz. In S21 setup choose 4.431–4.433 MHz and 201 points (nominal step 10 Hz). Calibrate on that exact grid, connect the DUT, and check `Live chart` to locate the passband. Select `BPF` or `AUTO`, open `Filter Check`, then record peak level, −3 dB limits, bandwidth and equivalent Q. If −20/−60 dB crossings are missing, widen the span and recalibrate; do not widen so much that the narrow passband is under-sampled. Example synthetic BPF screens in section 6 illustrate the workflow, not the specifications of the real CW filter.

### B. Passive low-pass filter

Choose a span from well below the expected cutoff to well into its stopband, without exceeding 1300 MHz. Calibrate S21, choose LPF and measure. Check the observed reference and `Cutoff -3 dB`, then `WIDTHS` (the displayed page is FILTER CUTS for LPF) and `DETAIL` for the high-side slope. For HPF use the mirrored procedure and ensure the high-frequency passband is captured.

### C. Coaxial cable of known length

Use the actual datasheet VF (for example 0.66), a known 10 m cable and a disconnected/open far end. Calibrate HF and VHF/UHF, connect the near end to PORT 1, select VF and `MEASURE`. Compare OVERVIEW and DETAIL via `VIEW`. Move the marker to the same plausible echo; record VF, nominal resolution, and observed distance. Repeat after attaching a known load at the far end to see how the echo changes. A disagreement prompts checking VF, reference plane, aliasing or calibration, not blindly accepting the highest peak.

### D. Computer-assisted CW filter sweep

Enter PC Link in RAW, connect Saver and set 4.431–4.433 MHz. Begin with one segment, calibrate with the host workflow, then test multi-segment sweeps as needed. Compare calibrated S21 and the standalone instrument using equivalent reference planes. Save results in Saver. Stop, disconnect, unplug and press middle to resume local use. Do not compare RAW and calibrated insertion-loss numbers as if equivalent.

## 9. Troubleshooting

| Symptom / message | Likely reason and action |
|---|---|
| S21 `Needed`, `NO CAL` or `RAW` | Selected record absent or does not cover span. Check slot, use Recall range or calibrate exact grid. |
| `Weak THRU: check cable / loads` | Ports not joined, bad cable or inadequate tracking signal. Check connection and repeat THRU. |
| `Receiver / reference error`, `Invalid calibration` | Acquisition or correction failed. Check connections, retry, verify THRU; recalibrate if persistent. |
| `Recalibrate on this frequency grid` | Interpolation at a gain boundary or invalid calibration. Use exact sweep grid. |
| S21 keypad rejects frequency | Units or limits wrong, Start ≥ Stop. Enter endpoints in valid order. |
| `Widen span or reduce points` | Filter span has fewer integer-Hz intervals than points−1. Increase span or reduce point count. |
| `AUTO unclear` / missing or multiple cuts | Adjust span, increase points, select known filter type; no forced invalid result. |
| Insertion loss N/A | RAW or invalid data. Perform S21 calibration, verify coverage and acquisition. |
| Deep rejection near floor | Numerical floor, leakage or hardware noise. Do not claim measured dynamic range from it. |
| USB port absent | Enter PC Link, check data cable and OS serial-device recognition/permissions. Try another cable/port. |
| Saver cannot connect | Close other serial clients; select correct port; verify `ping` separately. Use a tested Saver version. |
| `ERR: calibration unavailable for range` | With `cal on` both records must cover the grid. Recalibrate or use `cal off` and calibrate on PC. |
| `ERR: RF or calibration error; scan discarded` | Failed scan. Inspect RF connections, calibration and bounds, then repeat. |
| PC Link screen remains after unplugging | Expected: press physical middle button to return to RF Toolbox. |
| `HF missing`, `VHF missing`, `ULTRA optional` | Required saved SOL not present/valid. Calibrate the relevant exact preset; ULTRA not mandatory. |
| TDR `No valid sweep - retry` | Saved band acquisition or transform failed. Verify calibration, connections and power, then retry. |
| TDR peak at unexpected distance | Wrong VF, reference plane, launch reflection, distant alias or multiple echoes. Compare OVERVIEW, verify with known cable and repeat. |
| `One band only` | Only one saved band produced a valid trace. It is usable with added caution; restore other SOLs for comparison. |
| Calibration lost or save failure | Verify power, slot and calibration standard, do not repeatedly overwrite a valuable record. Recalibrate only the affected record; report reproducible failures. |

## 10. Limits and support

RF Toolbox v0.4.0 is a stable functional release, not a metrological certification. S21 calibration is tracking/isolation only; the Filter Check algorithm characterizes the sampled shape; TDR is a bandpass impulse display with finite bandwidth, aliasing and VF uncertainty. Optional ULTRA performance has not been quantitatively characterized. HPF/BRF algorithms are covered by native tests; physical testing of all such filters is not claimed. See [VALIDATION.md](VALIDATION.md) for evidence and limits.

For a reproducible issue, record instrument revision, firmware identification from Settings → About, tool, exact range/point count/slot, CAL or RAW status, standards and DUT, VF/view where relevant, steps and expected/actual results. Attach a photograph or safe measurement export if useful. Do not publish private calibration dumps or unrelated personal data. Report issues on this independent fork.

Credits: see [AUTHORS.md](AUTHORS.md). Original NanoVNA-DipStick and wider NanoVNA community contributions are preserved. [GNU GPL v3](LICENSE).
