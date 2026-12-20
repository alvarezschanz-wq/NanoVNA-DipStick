#!/usr/bin/env python3
"""Reject incorrect board, vector, calibration overlap and missing MP2a markers."""
import struct
import sys
import unittest
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parents[1]/"pc"))
from check_fv3_toolbox_image import BASE, STACK, MAX_SIZE, MARKERS, validate

def synthetic(sp=STACK, reset=BASE+9, markers=MARKERS):
    data=struct.pack("<II", sp, reset)+b"\0".join(markers)
    return data+b"\0"*((-len(data))%4)

class ImageTest(unittest.TestCase):
    def test_valid(self):
        data=synthetic()
        self.assertEqual(validate(data),len(data))
    def test_bad_vectors(self):
        for sp, reset in ((0x20010000, BASE+9),(STACK,BASE+8),(STACK,BASE-1),(STACK,BASE+MAX_SIZE+1)):
            with self.assertRaises(ValueError):
                validate(synthetic(sp,reset))
    def test_oversize(self):
        with self.assertRaises(ValueError):
            validate(synthetic()+bytes(MAX_SIZE))
    def test_missing_identity(self):
        with self.assertRaises(ValueError):
            validate(synthetic(markers=MARKERS[2:]))
if __name__=="__main__":
    unittest.main()
