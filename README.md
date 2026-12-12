# C++ Circle Rasterization and Best-Fit Circle

**Candidate:** Yuvanesh Sv

## Development Environment
- OS: Windows 11 (64-bit)
- IDE: Microsoft Visual Studio Community 2026
- Toolset: MSVC v145
- Language: C++

## Dependencies
- OpenGL
- GLUT (`glut.h`, `glut32.lib`, `glut32.dll`, included)
- Desktop development with C++ workload

## Build Instructions
1. Open `Source_Code/Assignment.sln`.
2. Select **Debug | Win32** (the GLUT library is 32-bit).
3. If v145 is not installed, change the Platform Toolset in Project Properties.
4. Choose **Build > Rebuild Solution**.

## Run Instructions
Press **Ctrl+F5**. If `glut32.dll` is reported missing, copy it beside the `.exe`.
Both problems run in one application as separate modes.

## Problem 1 Controls
| Input | Action |
|---|---|
| `1` | Switch to circle rasterization |
| Left-click and drag | Set centre and radius |
| Release | Rasterize the circle |
| `Esc` | Exit |

## Problem 2 Controls
| Input | Action |
|---|---|
| `2` | Switch to best-fit circle |
| Left-click a point | Select or deselect |
| `G` | Fit and draw the circle |
| `C` | Clear selection and circle |
| `Esc` | Exit |

## Algorithms
**Rasterization:** on a 20 × 20 grid, a point is selected if its distance from the
circle's circumference is at most half the grid spacing. The minimum and maximum
selected distances give the inner and outer circles.

**Best fit:** algebraic least squares on x² + y² + Ax + By + C = 0, with the 3 × 3
system solved by Gauss-Jordan elimination with partial pivoting.

See `Documentation/Algorithm_Explanation.pdf` for details.

## Known Limitations
- The grid is not rebuilt when the window is resized.
- The fit minimizes algebraic error, not true geometric distance.
- At least 3 non-collinear points are required.
- Messages and fit results appear only in the console.
- Ellipse fitting (extra credit) is not implemented.
