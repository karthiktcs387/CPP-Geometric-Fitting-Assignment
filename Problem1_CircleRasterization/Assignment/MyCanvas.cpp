#include "MyCanvas.h"
#include <iostream>
#include <cmath>
#include <cstdlib>
#include <limits>
#include <algorithm>

MyCanvas::MyCanvas()
    : centerX(0),
    centerY(0),
    radius(0.0),
    innerRadius(0.0),
    outerRadius(0.0),
    isDrawing(false),
    hasCircle(false),
    hasRasterized(false)
{
}

MyCanvas::~MyCanvas()
{
}

// Create the 20 x 20 grid
void MyCanvas::initializeGrid()
{
    gridPoints.clear();

    const int rows = 20;
    const int cols = 20;

    double spacingX = static_cast<double>(_width) / (cols + 1);
    double spacingY = static_cast<double>(_height) / (rows + 1);

    for (int row = 0; row < rows; row++)
    {
        for (int col = 0; col < cols; col++)
        {
            GridPoint point;

            point.x = static_cast<int>((col + 1) * spacingX);
            point.y = static_cast<int>((row + 1) * spacingY);
            point.selected = false;

            gridPoints.push_back(point);
        }
    }
}

// Reset previous circle and selected points
void MyCanvas::resetCircle()
{
    radius = 0.0;
    innerRadius = 0.0;
    outerRadius = 0.0;

    isDrawing = false;
    hasCircle = false;
    hasRasterized = false;

    initializeGrid();
}

// Identify grid points close to the circle boundary
void MyCanvas::rasterizeCircle()
{
    initializeGrid();

    double spacingX = static_cast<double>(_width) / 21.0;
    double spacingY = static_cast<double>(_height) / 21.0;

    double tolerance = (std::min)(spacingX, spacingY) / 2.0;

    innerRadius = std::numeric_limits<double>::max();
    outerRadius = 0.0;

    int selectedCount = 0;

    for (GridPoint& point : gridPoints)
    {
        double dx = static_cast<double>(point.x) - centerX;
        double dy = static_cast<double>(point.y) - centerY;

        double distance = std::sqrt(dx * dx + dy * dy);

        double error = std::abs(distance - radius);

        if (error <= tolerance)
        {
            point.selected = true;

            innerRadius = (std::min)(innerRadius, distance);
            outerRadius = (std::max)(outerRadius, distance);

            selectedCount++;
        }
    }

    hasRasterized = selectedCount > 0;

    if (!hasRasterized)
    {
        innerRadius = 0.0;
        outerRadius = 0.0;
    }

    std::cout << "\nCircle Rasterization Results\n";
    std::cout << "Center: (" << centerX << ", " << centerY << ")\n";
    std::cout << "Original Radius: " << radius << "\n";
    std::cout << "Selected Points: " << selectedCount << "\n";
    std::cout << "Inner Radius: " << innerRadius << "\n";
    std::cout << "Outer Radius: " << outerRadius << "\n";
}

// Display the grid and circles
void MyCanvas::display()
{
    clear();

    if (gridPoints.empty())
    {
        initializeGrid();
    }

    // Draw the original blue circle
    if (hasCircle && radius > 0.0)
    {
        glLineWidth(3.0f);

        drawCircle(
            centerX,
            centerY,
            static_cast<GLuint>(std::round(radius)),
            0, 0, 255
        );
    }

    // Draw inner and outer red circles
    if (hasRasterized)
    {
        glLineWidth(1.0f);

        if (innerRadius > 0.0)
        {
            drawCircle(
                centerX,
                centerY,
                static_cast<GLuint>(std::round(innerRadius)),
                255, 0, 0
            );
        }

        if (outerRadius > 0.0)
        {
            drawCircle(
                centerX,
                centerY,
                static_cast<GLuint>(std::round(outerRadius)),
                255, 0, 0
            );
        }
    }

    // Draw gray and selected blue grid points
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

// Handle mouse button events
void MyCanvas::onMouseButton(
    int button, int state, int x, int y)
{
    if (button == GLUT_LEFT_BUTTON)
    {
        if (state == GLUT_DOWN)
        {
            resetCircle();

            centerX = x;
            centerY = y;

            isDrawing = true;
            hasCircle = true;
        }
        else if (state == GLUT_UP && isDrawing)
        {
            double dx = static_cast<double>(x) - centerX;
            double dy = static_cast<double>(y) - centerY;

            radius = std::sqrt(dx * dx + dy * dy);

            isDrawing = false;

            if (radius > 0.0)
            {
                rasterizeCircle();
            }
            else
            {
                hasCircle = false;
            }
        }
    }

    refresh();
}

// Handle mouse dragging
void MyCanvas::onMouseMotion(int x, int y)
{
    if (isDrawing)
    {
        double dx = static_cast<double>(x) - centerX;
        double dy = static_cast<double>(y) - centerY;

        radius = std::sqrt(dx * dx + dy * dy);

        refresh();
    }
}

// Handle keyboard events
void MyCanvas::onKeyboard(
    unsigned char key, int x, int y)
{
    switch (key)
    {
    case 27:
        std::exit(0);
        break;

    case 'c':
    case 'C':
        resetCircle();
        break;

    default:
        break;
    }

    refresh();
}