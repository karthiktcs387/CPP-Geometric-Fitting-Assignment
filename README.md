# C++ Geometric Fitting & Circle Rasterization

![Language](https://img.shields.io/badge/Language-C%2B%2B-blue)
![OpenGL](https://img.shields.io/badge/Graphics-OpenGL-green)
![IDE](https://img.shields.io/badge/IDE-Visual%20Studio-purple)
![Platform](https://img.shields.io/badge/Platform-Windows-blue)
![Status](https://img.shields.io/badge/Status-Implemented-brightgreen)

## Project Overview

An interactive computational geometry application developed using C++, OpenGL, and GLUT. The project implements circle rasterization, least-squares circle fitting, and best-fit ellipse generation through mathematical algorithms and real-time graphical visualization.

The application demonstrates object-oriented programming, numerical linear algebra, computational geometry, event-driven programming, and interactive computer graphics.

## Project Objectives

- Implement interactive geometric shape generation.
- Identify grid points near a circle's circumference.
- Calculate best-fit circles using least-squares approximation.
- Generate ellipses from user-selected data points.
- Handle invalid and degenerate geometric inputs.
- Visualize mathematical computations using OpenGL.

## Technologies Used

| Technology | Purpose |
|---|---|
| C++ | Core application development |
| OpenGL | Graphical rendering |
| GLUT | Window management and event handling |
| STL | Data structures and algorithms |
| Visual Studio 2026 | Development, compilation and debugging |
| Numerical Linear Algebra | Geometric fitting and equation solving |
| Git & GitHub | Version control and source code management |

## Problem 1 – Circle Rasterization

An interactive application that rasterizes a user-defined circle on a two-dimensional grid.

### Key Features

- 20 × 20 grid containing 400 equally spaced points.
- Interactive circle creation using mouse input.
- Dynamic radius calculation.
- Euclidean distance-based point identification.
- Highlighting of grid points near the circumference.
- Blue original circle visualization.
- Inner and outer red boundary circles.

### Working Principle

1. Initialize the two-dimensional grid.
2. Capture the circle center through mouse input.
3. Calculate the radius dynamically while dragging.
4. Calculate the distance between the circle center and each grid point.
5. Identify grid points near the circumference.
6. Determine the inner and outer boundary radii.
7. Render the resulting geometric shapes.

### Mathematical Formula

The Euclidean distance between two points is calculated as:

```text
d = sqrt((x - cx)² + (y - cy)²)
```

Where:

- `x, y` represent the grid-point coordinates.
- `cx, cy` represent the circle center.
- `d` represents the distance from the center.

## Problem 2 – Best-Fit Circle

An interactive geometric fitting application that calculates a circle approximating a collection of user-selected grid points using algebraic least squares.

### Key Features

- Interactive selection and deselection of grid points.
- Automatic circle center and radius estimation.
- Algebraic least-squares approximation.
- Minimum-point validation.
- Collinear-point detection.
- Radial Root Mean Square Error (RMSE) calculation.
- Red best-fit circle visualization.

### Mathematical Model

The standard circle equation is:

```text
(x - a)² + (y - b)² = r²
```

Where:

- `a, b` represent the estimated circle center.
- `r` represents the estimated radius.
- `x, y` represent the selected data points.

### Algorithm Workflow

```text
Select Grid Points
        |
        v
Validate Input Points
        |
        v
Calculate Centroid
        |
        v
Construct Least-Squares Equations
        |
        v
Solve for Circle Center
        |
        v
Calculate Radius and RMSE
        |
        v
Render Best-Fit Circle
```

The algorithm estimates circle parameters by solving a centered algebraic least-squares system.

## Extra Credit – Best-Fit Ellipse

An additional implementation that generates an ellipse approximating selected grid points using numerical linear algebra and algebraic least-squares techniques.

### Key Features

- Minimum five-point input validation.
- Coordinate normalization for numerical stability.
- Gaussian elimination with partial pivoting.
- Automatic ellipse center estimation.
- Major and minor radius calculation.
- Rotation-angle estimation.
- Support for rotated ellipses.
- Invalid and degenerate ellipse detection.
- Green ellipse visualization.

### Mathematical Model

The general quadratic equation used for ellipse fitting is:

```text
Ax² + Bxy + Cy² + Dx + Ey = 1
```

A valid ellipse requires a suitable positive-definite quadratic form, including the condition:

```text
4AC - B² > 0
```

### Algorithm Workflow

```text
Select Grid Points
        |
        v
Validate Minimum Point Count
        |
        v
Calculate Centroid
        |
        v
Normalize Coordinates
        |
        v
Construct Least-Squares Matrix
        |
        v
Gaussian Elimination
        |
        v
Validate Ellipse Geometry
        |
        v
Calculate Center, Axes and Rotation
        |
        v
Render Best-Fit Ellipse
```

The algorithm extracts geometric parameters from the fitted quadratic coefficients using eigenvalue-based calculations.

## Application Controls

### Problem 1 – Circle Rasterization

| Control | Action |
|---|---|
| Left Mouse Click | Define circle center |
| Mouse Drag | Adjust circle radius |
| Mouse Release | Complete circle creation |
| C | Clear the canvas |

### Problem 2 – Circle and Ellipse Fitting

| Control | Action |
|---|---|
| Left Mouse Click | Select a grid point |
| Click Selected Point | Deselect the point |
| G | Generate best-fit circle |
| E | Generate best-fit ellipse |
| C | Clear all selections and shapes |
| Esc | Exit the application |

### Visualization Colors

| Color | Representation |
|---|---|
| Gray | Unselected grid points |
| Blue | Selected grid points |
| Red | Best-fit circle in Problem 2 |
| Green | Best-fit ellipse |

## Repository Structure

```text
CPP-Geometric-Fitting-Assignment/
|
|-- Problem1_CircleRasterization/
|   |-- Assignment.sln
|   |-- Assignment/
|       |-- Canvas.cpp
|       |-- Canvas.h
|       |-- MyCanvas.cpp
|       |-- MyCanvas.h
|       |-- main.cpp
|       |-- Assignment.vcxproj
|       |-- Assignment.vcxproj.filters
|       |-- glut.h
|       |-- glut32.dll
|       |-- glut32.lib
|
|-- Problem2_BestFitCircle/
|   |-- Assignment.sln
|   |-- Assignment/
|       |-- Canvas.cpp
|       |-- Canvas.h
|       |-- MyCanvas.cpp
|       |-- MyCanvas.h
|       |-- main.cpp
|       |-- Assignment.vcxproj
|       |-- Assignment.vcxproj.filters
|       |-- glut.h
|       |-- glut32.dll
|       |-- glut32.lib
|
|-- .gitignore
|-- README.md
```

## Installation and Execution

### Prerequisites

- Windows 10 or Windows 11
- Microsoft Visual Studio
- Desktop Development with C++ workload
- MSVC C++ Build Tools
- Windows SDK
- OpenGL and GLUT dependencies

### 1. Clone the Repository

```bash
git clone https://github.com/karthiktcs387/CPP-Geometric-Fitting-Assignment.git
```

### 2. Navigate to the Project

```bash
cd CPP-Geometric-Fitting-Assignment
```

### 3. Open the Solution

For circle rasterization, open:

```text
Problem1_CircleRasterization/Assignment.sln
```

For circle and ellipse fitting, open:

```text
Problem2_BestFitCircle/Assignment.sln
```

### 4. Configure Visual Studio

Select the following configuration:

```text
Configuration: Debug
Platform: Win32
Platform Toolset: Installed MSVC Toolset
```

Retarget the solution to an installed platform toolset if necessary.

### 5. Build the Project

Press:

```text
Ctrl + Shift + B
```

### 6. Run the Application

Press:

```text
Ctrl + F5
```

If a missing GLUT DLL error occurs, ensure the supplied `glut32.dll` is available in the executable directory.

## Error Handling and Validation

The application implements validation mechanisms for:

- Insufficient selected points.
- Collinear point distributions.
- Singular linear systems.
- Invalid circle parameters.
- Invalid ellipse coefficients.
- Degenerate geometric shapes.
- Non-finite numerical results.
- Outdated fitted shapes after selection changes.

## Time and Space Complexity

| Operation | Time Complexity | Auxiliary Space |
|---|---|---|
| Grid initialization | O(N) | O(N) |
| Grid-point selection | O(N) | O(1) |
| Circle rasterization | O(N) | O(N) |
| Least-squares circle fitting | O(N) | O(N) |
| Least-squares ellipse fitting | O(N) | O(N) |
| Gaussian elimination | O(K³) | O(K²) |
| Shape rendering | O(S) | O(1) |

Where:

- `N` represents the number of processed points.
- `K` represents the linear system dimension, fixed at five for ellipse fitting.
- `S` represents the number of rendering segments.

## Functional Test Cases

| Test Case | Expected Result |
|---|---|
| Draw a circle using mouse input | Circle is displayed |
| Select an unselected grid point | Point turns blue |
| Deselect a selected grid point | Point turns gray |
| Select fewer than three points and press G | Validation message |
| Select three non-collinear points and press G | Red circle |
| Select collinear points and press G | Validation message |
| Select fewer than five points and press E | Validation message |
| Select points in an oval pattern and press E | Green ellipse |
| Select points in a rotated oval pattern and press E | Rotated ellipse |
| Press C | Clear all selections and shapes |
| Press Esc in Problem 2 | Exit application |

## Technical Highlights

- Object-oriented architecture using class inheritance.
- Event-driven mouse and keyboard interaction.
- Dynamic graphical rendering using OpenGL.
- Euclidean distance-based geometric calculations.
- Algebraic least-squares approximation.
- Coordinate normalization for numerical stability.
- Gaussian elimination with partial pivoting.
- Eigenvalue-based ellipse parameter extraction.
- Input validation and exception-prevention mechanisms.
- Modular source code organization.

## Limitations

- Circle and ellipse fitting use algebraic least-squares approximation rather than geometric-distance optimization.
- Irregular point distributions may not produce valid ellipse geometry.
- The application uses legacy OpenGL and GLUT dependencies.
- The supplied Visual Studio projects target the Win32 platform.

## Future Enhancements

- Geometric least-squares optimization.
- Robust fitting using RANSAC.
- Adjustable grid dimensions.
- Interactive zoom and pan functionality.
- Real-time fitting during point selection.
- Export of calculated geometric parameters.
- Modern OpenGL rendering.
- Cross-platform support.

## Learning Outcomes

This project demonstrates practical knowledge of:

- C++ Programming
- Object-Oriented Programming
- Data Structures and Algorithms
- Computational Geometry
- Computer Graphics
- Numerical Methods
- Linear Algebra
- Mathematical Modeling
- Software Testing and Debugging
- Git and Version Control

## Author

**Neerugatti Karthik**

B.Tech – Computer Science and Engineering

Software Development | Python | C++ | Data Science | Artificial Intelligence

**GitHub:** [karthiktcs387](https://github.com/karthiktcs387)

---

Developed as part of a C++ Coding Challenge, demonstrating computational geometry, mathematical problem-solving, numerical algorithms, and interactive graphical application development.
