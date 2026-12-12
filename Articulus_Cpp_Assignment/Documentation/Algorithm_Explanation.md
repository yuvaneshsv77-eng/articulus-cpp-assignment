# Algorithm Explanation
## Articulus C++ Coding Assignment

## 1. Problem 1 – Circle Rasterization

### 1.1 Grid Generation

The application generates a 20 × 20 grid of points.

The grid points are distributed uniformly within the drawing area using a fixed margin and spacing.

For a grid with spacing \(s\), the position of each grid point is calculated using:

\[
x_i = x_0 + i \cdot s
\]

\[
y_j = y_0 + j \cdot s
\]

where \(i,j\) represent grid indices.

### 1.2 Coordinate Mapping

Mouse coordinates are used to determine the circle center and radius.

The circle center is stored at the actual mouse position rather than being snapped to a grid point.

The Euclidean distance between two points is:

\[
d = \sqrt{(x_2-x_1)^2+(y_2-y_1)^2}
\]

### 1.3 Circle Radius Calculation

When the user drags the mouse, the distance between the initial mouse position and the current mouse position determines the radius.

\[
r = \sqrt{(x_m-x_c)^2+(y_m-y_c)^2}
\]

Here, \((x_c,y_c)\) represents the center and \((x_m,y_m)\) represents the current mouse position.

### 1.4 Nearest-Point Selection

For each grid point, the algorithm calculates its distance from the circle center.

\[
d_i = \sqrt{(x_i-x_c)^2+(y_i-y_c)^2}
\]

The radial error is:

\[
e_i = |d_i-r|
\]

A grid point is selected when its radial error is within half the grid spacing:

\[
e_i \leq \frac{s}{2}
\]

This selects grid points that best approximate the circumference within the chosen tolerance.

### 1.5 Inner and Outer Circles

For all selected grid points, the algorithm determines:

\[
r_{\text{inner}} = \min(d_i)
\]

\[
r_{\text{outer}} = \max(d_i)
\]

These values are used to draw the inner and outer boundary circles around the original circle.

## 2. Problem 2 – Best-Fit Circle

### 2.1 Point Selection

The user selects grid points by clicking them. Each point changes between selected and unselected states.

The selected points are stored and used as input for the fitting algorithm.

### 2.2 Least-Squares Circle Fitting

A general circle is represented by:

\[
(x-a)^2+(y-b)^2=r^2
\]

Expanding and rearranging:

\[
x^2+y^2+Ax+By+C=0
\]

where:

\[
a=-\frac{A}{2}, \qquad b=-\frac{B}{2}
\]

and:

\[
r=\sqrt{a^2+b^2-C}
\]

For each selected point \((x_i,y_i)\), the algorithm minimizes the squared algebraic residual:

\[
\sum_i(x_i^2+y_i^2+Ax_i+By_i+C)^2
\]

### 2.3 Normal Equations

The least-squares problem produces a system of three linear equations.

The implementation calculates the required sums and constructs a 3 × 3 coefficient matrix.

The resulting system is solved for the unknown coefficients \(C,A,B\).

### 2.4 Gauss-Jordan Elimination

The 3 × 4 augmented matrix is reduced using Gauss-Jordan elimination.

Partial pivoting selects the largest available pivot in each column to improve numerical stability.

Each pivot row is normalized and the column is eliminated from all other rows, so the last column gives C, A and B without back substitution.

### 2.5 Circle Reconstruction

After solving the system, the center is calculated as:

\[
a=-\frac{A}{2}
\]

\[
b=-\frac{B}{2}
\]

The radius is calculated as:

\[
r=\sqrt{a^2+b^2-C}
\]

The application uses the resulting center and radius to display the fitted circle.

### 2.6 Invalid Input Handling

The fitting operation checks whether enough selected points are available and whether the system can be solved.

Degenerate or singular systems are rejected rather than producing an invalid circle.

## 3. Conclusion

The project demonstrates interactive geometric rasterization and algebraic least-squares circle fitting using C++. The two problems share the same grid-based graphical interface and are accessible through separate application modes.