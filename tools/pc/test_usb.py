#!/usr/bin/env python3
"""Test private DipStick-F USB alpha2 COM connection, no RF commands sent."""
import argparse
import time
import sys
try:
    import serial
    from serial.tools import list_ports
except ImportError:
    sys.exit('Install pyserial: py -m pip install pyserial')

def main():
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument('port', nargs='?', help='COM number, e.g. COM5')
    p.add_argument('--list',action='store_true',help='list available serial ports')
    p.add_argument('--count',type=int,default=100,help='number of pings')
    args=p.parse_args()
    if args.list:
        for port in list_ports.comports(): print(port.device, port.description, port.hwid)
        return
    if not args.port or not 1 <= args.count <= 10000: p.error('port and count 1..10000 required')
    with serial.Serial(args.port,115200,timeout=3,write_timeout=3) as ser:
        ser.reset_input_buffer()
        def response(expected):
            actual=ser.read_until(b'ch> ',size=512)
            if actual!=expected+b'ch> ':
                raise RuntimeError(f'Expected {expected!r}; received {actual!r}')
        def cmd(request,expected):
            ser.write(request+b'\r');response(expected+b'\r\n')
        ser.write(b'\r');response(b'')
        cmd(b'help',b'help version info ping sweep scan frequencies data pause resume cal')
        cmd(b'version',b'0.3.0')
        cmd(b'info',b'NanoVNA-F\r\nDipStick-F V0.3-USB-alpha2\r\n50 kHz - 1300 MHz; 201 points; S11 S21')
        print('PASS identification')
        ser.write(b'pi');time.sleep(0.05);ser.write(b'ng\r\n');response(b'pong\r\n')
        ser.write(b'ping\rping\r');response(b'pong\r\n');response(b'pong\r\n')
        print('PASS fragmented and grouped requests')
        start=time.monotonic()
        for i in range(args.count): cmd(b'ping',b'pong')
        elapsed=time.monotonic()-start
        print(f'PASS {args.count} consecutive pings, {elapsed:.2f} s total')
        print('USB basic link verified; no RF functionality tested.')
if __name__=='__main__':
    try: main()
    except (serial.SerialException,RuntimeError,OSError) as e: sys.exit(f'FAIL: {e}')
