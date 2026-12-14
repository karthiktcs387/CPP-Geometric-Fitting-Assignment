#include "MyCanvas.h"
#include <iostream>
#include <cmath>
#include <cstdlib>
#include <algorithm>

MyCanvas::MyCanvas()
    : centerX(0.0),
    centerY(0.0),
    radius(0.0),
    hasCircle(false),
    ellipseCenterX(0.0),
    ellipseCenterY(0.0),
    majorRadius(0.0),
    minorRadius(0.0),
    rotationAngle(0.0),
    hasEllipse(false)
{
}

MyCanvas::~MyCanvas()
{
}

// Initialize 20 x 20 grid
void MyCanvas::initializeGrid()
{
    gridPoints.clear();

    double spacingX = static_cast<double>(_width) / 21.0;
    double spacingY = static_cast<double>(_height) / 21.0;

    for (int row = 0; row < 20; row++)
    {
        for (int col = 0; col < 20; col++)
        {
            GridPoint point;

            point.x = static_cast<int>((col + 1) * spacingX);
            point.y = static_cast<int>((row + 1) * spacingY);

            point.selected = false;

            gridPoints.push_back(point);
        }
    }
}

// Display grid, circle and ellipse
void MyCanvas::display()
{
    clear();

    if (gridPoints.empty())
    {
        initializeGrid();
    }

    if (hasCircle)
    {
        drawBestFitCircle();
    }

    if (hasEllipse)
    {
        drawBestFitEllipse();
    }

    glPointSize(5.0f);

    for (const GridPoint& point : gridPoints)
    {
        if (point.selected)
        {
            drawPoint(point.x, point.y, 0, 0, 255);
        }
        else
        {
            drawPoint(point.x, point.y, 127, 127, 127);
        }
    }

    swapBuffers();
}

// Select or deselect nearest grid point
void MyCanvas::togglePoint(int x, int y)
{
    const double selectionRadius = 8.0;

    double nearestDistance = selectionRadius;

    int nearestIndex = -1;

    for (int i = 0;
        i < static_cast<int>(gridPoints.size());
        i++)
    {
        double dx = gridPoints[i].x - x;
        double dy = gridPoints[i].y - y;

        double distance = std::sqrt(dx * dx + dy * dy);

        if (distance <= nearestDistance)
        {
            nearestDistance = distance;
            nearestIndex = i;
        }
    }

    if (nearestIndex != -1)
    {
        gridPoints[nearestIndex].selected =
            !gridPoints[nearestIndex].selected;

        hasCircle = false;
        hasEllipse = false;

        int count = 0;

        for (const GridPoint& point : gridPoints)
        {
            if (point.selected)
            {
                count++;
            }
        }

        std::cout << "Selected Points: "
            << count << std::endl;
    }
}

// Clear all selections and shapes
void MyCanvas::clearSelection()
{
    for (GridPoint& point : gridPoints)
    {
        point.selected = false;
    }

    centerX = 0.0;
    centerY = 0.0;
    radius = 0.0;

    ellipseCenterX = 0.0;
    ellipseCenterY = 0.0;

    majorRadius = 0.0;
    minorRadius = 0.0;
    rotationAngle = 0.0;

    hasCircle = false;
    hasEllipse = false;

    std::cout << "All selections cleared."
        << std::endl;
}

// Generate best-fit circle
void MyCanvas::generateBestFitCircle()
{
    hasCircle = false;
    hasEllipse = false;

    std::vector<GridPoint> selectedPoints;

    for (const GridPoint& point : gridPoints)
    {
        if (point.selected)
        {
            selectedPoints.push_back(point);
        }
    }

    int n = static_cast<int>(selectedPoints.size());

    if (n < 3)
    {
        std::cout << "Error: Select at least 3 points."
            << std::endl;

        return;
    }

    double meanX = 0.0;
    double meanY = 0.0;

    for (const GridPoint& point : selectedPoints)
    {
        meanX += point.x;
        meanY += point.y;
    }

    meanX /= n;
    meanY /= n;

    double Suu = 0.0;
    double Svv = 0.0;
    double Suv = 0.0;

    double Suuu = 0.0;
    double Svvv = 0.0;
    double Suvv = 0.0;
    double Svuu = 0.0;

    for (const GridPoint& point : selectedPoints)
    {
        double u = point.x - meanX;
        double v = point.y - meanY;

        Suu += u * u;
        Svv += v * v;
        Suv += u * v;

        Suuu += u * u * u;
        Svvv += v * v * v;

        Suvv += u * v * v;
        Svuu += v * u * u;
    }

    double A = (Suuu + Suvv) / 2.0;
    double B = (Svvv + Svuu) / 2.0;

    double determinant = Suu * Svv - Suv * Suv;

    if (std::abs(determinant) <=
        1e-12 * Suu * Svv)
    {
        std::cout << "Error: Collinear or unstable points."
            << std::endl;

        return;
    }

    double uc =
        (A * Svv - B * Suv) / determinant;

    double vc =
        (B * Suu - A * Suv) / determinant;

    centerX = meanX + uc;
    centerY = meanY + vc;

    radius = std::sqrt(
        uc * uc +
        vc * vc +
        (Suu + Svv) / n
    );

    if (!std::isfinite(centerX) ||
        !std::isfinite(centerY) ||
        !std::isfinite(radius) ||
        radius <= 0.0)
    {
        std::cout << "Error: Invalid circle."
            << std::endl;

        return;
    }

    hasCircle = true;

    double totalError = 0.0;

    for (const GridPoint& point : selectedPoints)
    {
        double dx = point.x - centerX;
        double dy = point.y - centerY;

        double distance = std::sqrt(dx * dx + dy * dy);

        double error = distance - radius;

        totalError += error * error;
    }

    double rmse = std::sqrt(totalError / n);

    std::cout << "\n============================\n";
    std::cout << "BEST-FIT CIRCLE RESULTS\n";
    std::cout << "============================\n";
    std::cout << "Selected Points: " << n << "\n";
    std::cout << "Center X: " << centerX << "\n";
    std::cout << "Center Y: " << centerY << "\n";
    std::cout << "Radius: " << radius << "\n";
    std::cout << "Diameter: " << 2.0 * radius << "\n";
    std::cout << "Radial RMSE: " << rmse << "\n";
    std::cout << "============================\n";
}

// Draw best-fit circle
void MyCanvas::drawBestFitCircle()
{
    const double PI = 3.14159265358979323846;

    const int segments = 360;

    glColor3ub(255, 0, 0);
    glLineWidth(2.0f);

    glBegin(GL_LINE_LOOP);

    for (int i = 0; i < segments; i++)
    {
        double angle = 2.0 * PI * i / segments;

        double x = centerX + radius * std::cos(angle);
        double y = centerY + radius * std::sin(angle);

        glVertex2d(x, _height - y);
    }

    glEnd();
}

// Gaussian elimination with partial pivoting
bool MyCanvas::solveLinearSystem(
    double matrix[5][6],
    double result[5])
{
    const int n = 5;

    for (int i = 0; i < n; i++)
    {
        int pivot = i;

        for (int row = i + 1; row < n; row++)
        {
            if (std::abs(matrix[row][i]) >
                std::abs(matrix[pivot][i]))
            {
                pivot = row;
            }
        }

        if (std::abs(matrix[pivot][i]) < 1e-12)
        {
            return false;
        }

        if (pivot != i)
        {
            for (int col = 0; col <= n; col++)
            {
                std::swap(
                    matrix[i][col],
                    matrix[pivot][col]
                );
            }
        }

        double divisor = matrix[i][i];

        for (int col = i; col <= n; col++)
        {
            matrix[i][col] /= divisor;
        }

        for (int row = 0; row < n; row++)
        {
            if (row == i)
            {
                continue;
            }

            double factor = matrix[row][i];

            for (int col = i; col <= n; col++)
            {
                matrix[row][col] -=
                    factor * matrix[i][col];
            }
        }
    }

    for (int i = 0; i < n; i++)
    {
        result[i] = matrix[i][n];

        if (!std::isfinite(result[i]))
        {
            return false;
        }
    }

    return true;
}

// Generate best-fit ellipse
void MyCanvas::generateBestFitEllipse()
{
    hasCircle = false;
    hasEllipse = false;

    std::vector<GridPoint> selectedPoints;

    for (const GridPoint& point : gridPoints)
    {
        if (point.selected)
        {
            selectedPoints.push_back(point);
        }
    }

    int n = static_cast<int>(selectedPoints.size());

    if (n < 5)
    {
        std::cout << "Error: Select at least 5 points."
            << std::endl;

        return;
    }

    // Calculate centroid
    double meanX = 0.0;
    double meanY = 0.0;

    for (const GridPoint& point : selectedPoints)
    {
        meanX += point.x;
        meanY += point.y;
    }

    meanX /= n;
    meanY /= n;

    // Normalize coordinates for numerical stability
    double scale = 0.0;

    for (const GridPoint& point : selectedPoints)
    {
        double dx = point.x - meanX;
        double dy = point.y - meanY;

        scale += dx * dx + dy * dy;
    }

    scale = std::sqrt(scale / n);

    if (scale < 1e-12)
    {
        std::cout << "Error: Invalid point distribution."
            << std::endl;

        return;
    }

    double matrix[5][6] = {};
    double result[5] = {};

    // Fit equation:
    // A*x*x + B*x*y + C*y*y + D*x + E*y = 1

    for (const GridPoint& point : selectedPoints)
    {
        double x = (point.x - meanX) / scale;
        double y = (point.y - meanY) / scale;

        double features[5] =
        {
            x * x,
            x * y,
            y * y,
            x,
            y
        };

        for (int row = 0; row < 5; row++)
        {
            for (int col = 0; col < 5; col++)
            {
                matrix[row][col] +=
                    features[row] * features[col];
            }

            matrix[row][5] += features[row];
        }
    }

    if (!solveLinearSystem(matrix, result))
    {
        std::cout << "Error: Cannot fit ellipse to these points."
            << std::endl;

        return;
    }

    double A = result[0];
    double B = result[1];
    double C = result[2];
    double D = result[3];
    double E = result[4];

    double determinant = 4.0 * A * C - B * B;

    // A valid ellipse requires a positive-definite
    // quadratic form.
    if (determinant <= 1e-12 || A <= 0.0 || C <= 0.0)
    {
        std::cout << "Error: Selected points do not produce "
            << "a valid ellipse. Try an oval pattern."
            << std::endl;

        return;
    }

    // Calculate normalized ellipse center
    double cx = (B * E - 2.0 * C * D) / determinant;

    double cy = (B * D - 2.0 * A * E) / determinant;

    double k =
        1.0 -
        (A * cx * cx +
            B * cx * cy +
            C * cy * cy +
            D * cx +
            E * cy);

    // Eigenvalues of the quadratic form
    double difference = A - C;

    double root = std::sqrt(
        difference * difference + B * B
    );

    double lambdaMin =
        (A + C - root) / 2.0;

    double lambdaMax =
        (A + C + root) / 2.0;

    if (lambdaMin <= 1e-12 ||
        lambdaMax <= 1e-12 ||
        k <= 0.0)
    {
        std::cout << "Error: Invalid ellipse geometry."
            << std::endl;

        return;
    }

    // Calculate major and minor radii
    majorRadius =
        scale * std::sqrt(k / lambdaMin);

    minorRadius =
        scale * std::sqrt(k / lambdaMax);

    // Calculate ellipse rotation
    const double PI = 3.14159265358979323846;

    rotationAngle =
        0.5 * std::atan2(B, A - C) + PI / 2.0;

    // Convert center back to canvas coordinates
    ellipseCenterX = meanX + cx * scale;
    ellipseCenterY = meanY + cy * scale;

    if (!std::isfinite(majorRadius) ||
        !std::isfinite(minorRadius) ||
        !std::isfinite(ellipseCenterX) ||
        !std::isfinite(ellipseCenterY) ||
        !std::isfinite(rotationAngle) ||
        majorRadius <= 0.0 ||
        minorRadius <= 0.0)
    {
        std::cout << "Error: Invalid ellipse result."
            << std::endl;

        return;
    }

    hasEllipse = true;

    double angleDegrees =
        rotationAngle * 180.0 / PI;

    std::cout << "\n============================\n";
    std::cout << "BEST-FIT ELLIPSE RESULTS\n";
    std::cout << "============================\n";
    std::cout << "Selected Points: " << n << "\n";
    std::cout << "Center X: " << ellipseCenterX << "\n";
    std::cout << "Center Y: " << ellipseCenterY << "\n";
    std::cout << "Major Radius: " << majorRadius << "\n";
    std::cout << "Minor Radius: " << minorRadius << "\n";
    std::cout << "Rotation Angle: "
        << angleDegrees << " degrees\n";
    std::cout << "============================\n";
}

// Draw best-fit ellipse
void MyCanvas::drawBestFitEllipse()
{
    const double PI = 3.14159265358979323846;

    const int segments = 360;

    double cosAngle = std::cos(rotationAngle);
    double sinAngle = std::sin(rotationAngle);

    glColor3ub(0, 150, 0);
    glLineWidth(2.0f);

    glBegin(GL_LINE_LOOP);

    for (int i = 0; i < segments; i++)
    {
        double t = 2.0 * PI * i / segments;

        double localX = majorRadius * std::cos(t);
        double localY = minorRadius * std::sin(t);

        double x =
            ellipseCenterX +
            localX * cosAngle -
            localY * sinAngle;

        double y =
            ellipseCenterY +
            localX * sinAngle +
            localY * cosAngle;

        glVertex2d(x, _height - y);
    }

    glEnd();
}

// Handle mouse clicks
void MyCanvas::onMouseButton(
    int button, int state, int x, int y)
{
    if (button == GLUT_LEFT_BUTTON &&
        state == GLUT_DOWN)
    {
        togglePoint(x, y);

        refresh();
    }
}

// Mouse dragging is not required
void MyCanvas::onMouseMotion(int, int)
{
}

// Keyboard controls
void MyCanvas::onKeyboard(
    unsigned char key, int, int)
{
    switch (key)
    {
    case 'g':
    case 'G':
        generateBestFitCircle();
        break;

    case 'e':
    case 'E':
        generateBestFitEllipse();
        break;

    case 'c':
    case 'C':
        clearSelection();
        break;

    case 27:
        std::exit(0);
        break;

    default:
        break;
    }

    refresh();
}