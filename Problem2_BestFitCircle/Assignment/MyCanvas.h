#ifndef MyCanvas_h
#define MyCanvas_h

#include "Canvas.h"
#include <vector>

class MyCanvas : public Canvas
{
public:
    MyCanvas();
    virtual ~MyCanvas();

    void display() override;

    void onKeyboard(unsigned char key, int x, int y) override;

    void onMouseButton(int button, int state, int x, int y) override;

    void onMouseMotion(int x, int y) override;

private:

    struct GridPoint
    {
        int x;
        int y;
        bool selected;
    };

    std::vector<GridPoint> gridPoints;

    // Circle parameters
    double centerX;
    double centerY;
    double radius;

    bool hasCircle;

    // Ellipse parameters
    double ellipseCenterX;
    double ellipseCenterY;

    double majorRadius;
    double minorRadius;
    double rotationAngle;

    bool hasEllipse;

    // Grid functions
    void initializeGrid();
    void togglePoint(int x, int y);
    void clearSelection();

    // Circle functions
    void generateBestFitCircle();
    void drawBestFitCircle();

    // Ellipse functions
    void generateBestFitEllipse();
    void drawBestFitEllipse();

    // Linear equation solver
    bool solveLinearSystem(double matrix[5][6], double result[5]);
};

#endif