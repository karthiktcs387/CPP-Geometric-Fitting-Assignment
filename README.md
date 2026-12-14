\# C++ Geometric Fitting – Coding Challenge



\## Project Overview



An interactive C++ computer graphics application implementing Circle Rasterization, Best-Fit Circle, and Best-Fit Ellipse using OpenGL and GLUT.



The project demonstrates computational geometry, numerical algorithms, mathematical modeling, object-oriented programming, and interactive graphical visualization.



\## Technologies Used



\- C++

\- OpenGL

\- GLUT

\- Microsoft Visual Studio 2026

\- Standard Template Library (STL)

\- Computational Geometry

\- Numerical Linear Algebra

\- Git and GitHub



\## Problem 1 – Circle Rasterization



\### Features



\- Interactive 20 × 20 grid containing 400 points.

\- Mouse-based circle creation and dynamic radius calculation.

\- Euclidean distance-based grid-point identification.

\- Highlighting of grid points near the circle circumference.

\- Blue circle visualization.

\- Inner and outer red boundary circles.

\- Interactive mouse and keyboard controls.



\### Algorithm



1\. Initialize a grid containing 400 equally spaced points.

2\. Capture the circle center using a mouse click.

3\. Calculate the radius dynamically using mouse movement.

4\. Calculate the Euclidean distance between the circle center and each grid point.

5\. Identify and highlight grid points near the circumference.

6\. Calculate the inner and outer boundary radii.

7\. Render the circle and highlighted points using OpenGL.



\## Problem 2 – Best-Fit Circle



\### Features



\- Interactive grid-point selection and deselection.

\- Algebraic least-squares circle fitting.

\- Automatic circle center and radius calculation.

\- Minimum-point validation.

\- Collinear-point detection.

\- Root Mean Square Error (RMSE) calculation.

\- Red best-fit circle visualization.



\### Algorithm



The circle-fitting algorithm uses the algebraic least-squares method to estimate a circle from selected grid points.



1\. Collect the selected grid points.

2\. Validate that at least three points are selected.

3\. Calculate the centroid of the selected points.

4\. Translate coordinates relative to the centroid.

5\. Construct the least-squares equations.

6\. Solve the equations to determine the circle center.

7

