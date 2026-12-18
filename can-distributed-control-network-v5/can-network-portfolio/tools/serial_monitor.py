#!/usr/bin/env python3
"""Display Arduino Mega USB serial output from the CAN monitor bridge."""
import argparse
import sys
import serial

def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("port", help="Serial port, e.g. COM5 or /dev/ttyACM0")
    parser.add_argument("--baud", type=int, default=115200)
    args = parser.parse_args()
    try:
        with serial.Serial(args.port, args.baud, timeout=1) as ser:
            print(f"Listening on {args.port} at {args.baud} baud; Ctrl-C to stop.")
            while True:
                line = ser.readline()
                if line:
                    print(line.decode("ascii", errors="replace").rstrip())
    except KeyboardInterrupt:
        return 0
    except serial.SerialException as exc:
        print(f"Serial error: {exc}", file=sys.stderr)
        return 2

if __name__ == "__main__":
    raise SystemExit(main())
