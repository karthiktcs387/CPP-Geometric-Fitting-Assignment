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

    int centerX;
    int centerY;

    double radius;
    double innerRadius;
    double outerRadius;

    bool isDrawing;
    bool hasCircle;
    bool hasRasterized;

    void initializeGrid();
    void rasterizeCircle();
    void resetCircle();
};

#endif