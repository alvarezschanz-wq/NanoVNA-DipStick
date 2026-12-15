#!/usr/bin/env python3
"""Exercise real remote sweeps; optional calibrated THRU check. No Flash writes."""
import argparse
import csv
import math
import statistics
import sys
import time
try:
    import serial
except ImportError:
    sys.exit('Install pyserial: py -m pip install pyserial')

def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument('port')
    p.add_argument('--start', type=int, default=1000000)
    p.add_argument('--stop', type=int, default=30000000)
    p.add_argument('--points', type=int, default=101)
    p.add_argument('--count', type=int, default=1)
    p.add_argument('--corrected', action='store_true', help='require local S11 + S21 calibrations')
    p.add_argument('--expected-db', type=float, help='check S21 magnitude, only in corrected mode')
    p.add_argument('--tolerance-db', type=float, default=1.0)
    p.add_argument('--csv', help='save last sweep as complex CSV')
    a=p.parse_args()
    if not (50000 <= a.start < a.stop <= 1300000000 and 2<=a.points<=201 and a.stop-a.start>=a.points-1 and 1<=a.count<=1000): p.error('Invalid range, points or count')
    if a.expected_db is not None and not a.corrected: p.error('--expected-db requires --corrected')
    if a.tolerance_db<0: p.error('Negative tolerance')
    with serial.Serial(a.port,115200,timeout=15,write_timeout=3) as ser:
        ser.reset_input_buffer()
        def cmd(s):
            ser.write((s+'\r').encode('ascii'))
            raw=ser.read_until(b'ch> ',size=32768)
            if not raw.endswith(b'ch> '): raise RuntimeError(f'{s}: incomplete reply ({len(raw)} bytes)')
            result=raw[:-4].decode('ascii').strip().splitlines()
            if any(x.startswith('ERR:') for x in result): raise RuntimeError(f'{s}: {result}')
            return result
        cmd('')
        print('\n'.join(cmd('info')))
        cmd('cal on' if a.corrected else 'cal off')
        print('Calibration:', ' '.join(cmd('cal')))
        times=[]
        for k in range(a.count):
            t=time.monotonic()
            cmd(f'scan {a.start} {a.stop} {a.points}')
            times.append(time.monotonic()-t)
            f=list(map(int,cmd('frequencies')))
            expected=[a.start+(a.stop-a.start)*i//(a.points-1) for i in range(a.points)]
            if f!=expected: raise RuntimeError('Incorrect frequency vector')
            def read_data(ch):
                z=[complex(*map(float,line.split())) for line in cmd(f'data {ch}')]
                if len(z)!=a.points or not all(math.isfinite(x.real) and math.isfinite(x.imag) for x in z): raise RuntimeError(f'Invalid channel {ch}')
                return z
            s11,s21=read_data(0),read_data(1)
            db=[20*math.log10(max(abs(x),1e-30)) for x in s21]
            if a.expected_db is not None and any(abs(x-a.expected_db)>a.tolerance_db for x in db): raise RuntimeError(f'S21 outside tolerance: {min(db):.3f} to {max(db):.3f} dB')
            print(f'PASS scan {k+1}/{a.count}: {len(f)} points, {times[-1]:.3f}s RF; S21 {min(db):.3f} .. {max(db):.3f} dB')
        print(f'PASS {a.count} complete sweeps, mean acquisition {statistics.mean(times):.3f}s')
        if a.csv:
            with open(a.csv,'w',newline='') as file:
                w=csv.writer(file);w.writerow(['Hz','S11_re','S11_im','S21_re','S21_im'])
                w.writerows((hz,x.real,x.imag,y.real,y.imag) for hz,x,y in zip(f,s11,s21))
        cmd('cal off')

if __name__=='__main__':
    try: main()
    except (serial.SerialException, RuntimeError, ValueError, OSError) as e: sys.exit(f'FAIL: {e}')
