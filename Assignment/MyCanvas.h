#ifndef MyCanvas_h
#define MyCanvas_h

#include "Canvas.h"
#include <array>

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
    enum Mode
    {
        RasterizationMode,
        BestFitMode
    };

    struct GridPoint
    {
        double x;
        double y;
    };

    enum
    {
        kGridSize = 20,
        kGridPointCount = kGridSize * kGridSize
    };

    static const double kGridPadding;
    static const double kGridExtent;

    void initializeGrid();
    void drawGrid();
    void resetRasterization();
    void resetBestFit();
    void rasterizeCircle();
    void calculateBestFitCircle();
    void toggleGridPoint(int x, int y);
    int nearestGridPoint(int x, int y) const;
    GridPoint gridPoint(int index) const;
    double distance(double x0, double y0, double x1, double y1) const;

    Mode _mode;
    std::array<GridPoint, kGridPointCount> _gridPoints;
    std::array<bool, kGridPointCount> _rasterizedPoints;
    std::array<bool, kGridPointCount> _bestFitPoints;
    bool _drawingCircle;
    bool _rasterizationValid;
    bool _bestFitValid;
    double _circleCenterX;
    double _circleCenterY;
    double _circleRadius;
    double _innerRadius;
    double _outerRadius;
    double _fitCenterX;
    double _fitCenterY;
    double _fitRadius;
};

#endif // MyCanvas_h
