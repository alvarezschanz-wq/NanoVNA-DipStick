# RF Toolbox user guide — v0.4.0-RC1

For the original NanoVNA-F v1 only. Existing S11 tools and SOL calibration are retained. Use suitable calibration standards at the measurement reference plane, observe the instrument's input limits, and never connect an energized transmitter or a biased line without suitable protection.

## Transmission S21

Open **Advanced → Transmission S21**. Select the start/stop frequencies, point count (21/51/101/201) and calibration slot. Calibrate ISOLATION with the two ports separately terminated in 50 Ω, and THRU with the ports connected by the intended through path. Connect the device and use the live magnitude or phase plot and marker. The correction is a tracking/isolation model, not a full 12-term two-port SOLT. RAW measurements are not calibrated insertion loss. See [LEEME-S21.md](LEEME-S21.md) for the underlying method; use the RC build instructions instead of historical build commands.

## PC Link (USB)

Open **Advanced → PC Link (USB)**, connect the USB cable and select the instrument's serial port in NanoVNA Saver. The firmware uses USB CDC and permits up to 201 points per instrument segment; Saver can combine segments. RAW is the default when entering PC Link. Calibrate on the PC, or explicitly use `cal on` with suitable local calibrations covering the requested range and disable PC-side correction. Do not correct twice. Exit PC Link to resume local operation. See [LEEME-USB.md](LEEME-USB.md).

## Universal Filter Check

Open **Advanced → Filter Check** (or the Filter Check entry in S21 setup). Select an appropriate sweep and AUTO or LPF/HPF/BPF/BRF. Include passband and stopband portions. The graph and result pages provide cutoffs or widths, observed rejection/ripple, equivalent Q, slopes and shape factor where applicable. Crossings are relative to the observed reference level; unavailable or ambiguous parameters show N/A. AUTO classifies the measured shape rather than the circuit topology; select the type manually when necessary. See [LEEME-UNIVERSAL.md](LEEME-UNIVERSAL.md).

## Graphical TDR Auto Range

Save the appropriate SOL calibration(s) using the existing calibration menu. Open **Advanced → TDR Graph**. Select COAX or CUSTOM VF, then MEASURE. The instrument performs the available calibrated sweeps automatically. VIEW cycles between acquired curves without another sweep; SCAN repeats acquisition. Move the marker with the jog controls or touch the graph. The cable velocity factor is shared with Cable Check.

| View | SOL preset | Frequency range | Nominal distance scale | Displayed range |
|---|---|---|---:|---:|
| OVERVIEW | HF ALL (slot 0) | 1.5–31 MHz | 3.35 m | 335.36 m |
| DETAIL | VHF/UHF (slot 1) | 45–475 MHz | 0.23 m | 23.01 m |
| ULTRA (experimental) | TDR ULTRA (slot 4) | 45–1300 MHz | 0.0788 m | 7.88 m |

Values for 201 points and VF 0.66. These are nominal scales, not guaranteed accuracy or effective resolution. The Hann window broadens peaks; harmonic transitions and cable attenuation may reduce usable performance. Far echoes can alias into shorter ranges even if AUTO selects a view; compare bands. A matched cable end may not be visible. Open and short produce the same ideal magnitude and cannot be distinguished from magnitude alone. The displayed range is half the repetition period. The initial view is normally selected between OVERVIEW and DETAIL; ULTRA is available via VIEW or alone if it is the only valid acquisition.

**Optional wide SOL:** ULTRA requires a separate continuous 45–1300 MHz OPEN/SHORT/LOAD calibration. This shares slot 4 with This band only; replacement requires confirmation. Do not replace a calibration you need. No new calibration slot is created. Use standards suitable for 1.3 GHz and an independent verification load. Avoid interruption of power during any calibration write; S11 and S21 share flash pages, so persistence is not guaranteed under a failed write.

For Spanish instructions see [LEEME-V0.4.0-RC1.md](LEEME-V0.4.0-RC1.md). Historical notes on [Auto Range](LEEME-ALPHA3D.md) and [ULTRA](LEEME-ALPHA3E.md) describe implementation details; this RC manual takes precedence.
