# Testing Report
## Articulus C++ Coding Assignment

**Candidate:** Yuvanesh Sv

| Test Case | Expected Result | Observed Result | Status |
|---|---|---|---|
| Application startup | Application launches and grid appears | Application launched successfully; grid and console visible | PASS |
| Circle drag | Circle preview updates during dragging | Circle drawing interaction works | PASS |
| Circle rasterization | Circumference grid points highlighted | Highlighted grid points displayed | PASS |
| Problem 1 reset | Previous result cleared on a new drag | Previous points and circles cleared | PASS |
| Point selection | Selected points change color | Selection count updates correctly | PASS |
| Best-fit circle | Fitted circle is displayed | Circle generated; reported center approximately (183.35, 210.18), radius approximately 79.75 | PASS |
| Clear command | Selection and fitted circle are cleared | Console confirms grid selection and fitted circle cleared | PASS |
| Insufficient/invalid input | Application handles invalid selection safely | Fewer than 3 and collinear points rejected with a message; no crash | PASS |

## Testing Notes

- Both application modes were exercised.
- The best-fit circle calculation was tested with eight selected grid points.
- The application displayed the fitted circle and reported its calculated parameters.
- The clear command successfully reset the selection and fitted-circle result.

## Final Verification

A clean rebuild was performed from the final submission folder and all tests above passed.