
#include "MyCanvas.h"
#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <iostream>
#include <limits>

const double MyCanvas::kGridPadding = 20.0;
const double MyCanvas::kGridExtent = 360.0;

MyCanvas::MyCanvas()
: _mode(RasterizationMode)
, _drawingCircle(false)
, _rasterizationValid(false)
, _bestFitValid(false)
, _circleCenterX(0.0)
, _circleCenterY(0.0)
, _circleRadius(0.0)
, _innerRadius(0.0)
, _outerRadius(0.0)
, _fitCenterX(0.0)
, _fitCenterY(0.0)
, _fitRadius(0.0)
{
    initializeGrid();
    resetRasterization();
    resetBestFit();
}

MyCanvas::~MyCanvas()
{
}

void MyCanvas::display()
{
    clear();
    drawGrid();

    if (_mode == RasterizationMode) {
        if (_drawingCircle) {
            drawCircle(static_cast<GLint>(_circleCenterX), static_cast<GLint>(_circleCenterY),
                       static_cast<GLuint>(_circleRadius), 0, 0, 255, 2.5f);
        }
        else if (_rasterizationValid) {
            for (int i = 0; i < kGridPointCount; ++i) {
                if (_rasterizedPoints[i]) {
                    GridPoint point = gridPoint(i);
                    drawPoint(static_cast<GLint>(point.x), static_cast<GLint>(point.y),
                              0, 0, 255);
                }
            }

            drawCircle(static_cast<GLint>(_circleCenterX), static_cast<GLint>(_circleCenterY),
                       static_cast<GLuint>(_circleRadius), 0, 0, 255, 2.5f);
            drawCircle(static_cast<GLint>(_circleCenterX), static_cast<GLint>(_circleCenterY),
                       static_cast<GLuint>(_innerRadius), 255, 0, 0, 1.0f);
            drawCircle(static_cast<GLint>(_circleCenterX), static_cast<GLint>(_circleCenterY),
                       static_cast<GLuint>(_outerRadius), 255, 0, 0, 1.0f);
        }
    }
    else if (_bestFitValid) {
        drawCircle(static_cast<GLint>(_fitCenterX), static_cast<GLint>(_fitCenterY),
                   static_cast<GLuint>(_fitRadius), 0, 0, 255, 2.5f);
    }

    swapBuffers();
}

void MyCanvas::onMouseButton(int button, int state, int x, int y)
{
    if (button != GLUT_LEFT_BUTTON) {
        return;
    }

    const double logicalY = y;
    if (_mode == RasterizationMode) {
        if (state == GLUT_DOWN) {
            resetRasterization();
            _drawingCircle = true;
            _circleCenterX = x;
            _circleCenterY = logicalY;
            _circleRadius = 0.0;
        }
        else if (state == GLUT_UP && _drawingCircle) {
            _circleRadius = distance(_circleCenterX, _circleCenterY, x, logicalY);
            _drawingCircle = false;
            rasterizeCircle();
        }
    }
    else if (state == GLUT_DOWN) {
        toggleGridPoint(x, y);
    }

    refresh();
}

void MyCanvas::onMouseMotion(int x, int y)
{
    if (_mode == RasterizationMode && _drawingCircle) {
        _circleRadius = distance(_circleCenterX, _circleCenterY, x, y);
        refresh();
    }
}

void MyCanvas::onKeyboard(unsigned char key, int x, int y)
{
    switch (key) {
    case 27: // ESC
        exit(0);
        break;
    case '1':
        _mode = RasterizationMode;
        resetRasterization();
        std::cout << "Mode 1: Circle Rasterization" << std::endl;
        break;
    case '2':
        _mode = BestFitMode;
        resetBestFit();
        std::cout << "Mode 2: Best-Fit Circle" << std::endl;
        break;
    case 'g':
    case 'G':
        if (_mode == BestFitMode) {
            calculateBestFitCircle();
        }
        break;
    case 'c':
    case 'C':
        if (_mode == BestFitMode) {
            resetBestFit();
        }
        break;
    default:
        break;
    }
    refresh();
}

void MyCanvas::initializeGrid()
{
    const double spacing = kGridExtent / (kGridSize - 1);
    for (int row = 0; row < kGridSize; ++row) {
        for (int column = 0; column < kGridSize; ++column) {
            const int index = row * kGridSize + column;
            _gridPoints[index].x = kGridPadding + column * spacing;
            _gridPoints[index].y = kGridPadding + row * spacing;
        }
    }
}

void MyCanvas::drawGrid()
{
    for (int i = 0; i < kGridPointCount; ++i) {
        GridPoint point = gridPoint(i);
        GLubyte red = 127;
        GLubyte green = 127;
        GLubyte blue = 127;

        if (_mode == RasterizationMode && _rasterizedPoints[i]) {
            red = 0;
            green = 0;
            blue = 255;
        }
        else if (_mode == BestFitMode && _bestFitPoints[i]) {
            red = 0;
            green = 0;
            blue = 255;
        }

        drawPoint(static_cast<GLint>(point.x), static_cast<GLint>(point.y),
                  red, green, blue);
    }
}

void MyCanvas::resetRasterization()
{
    _drawingCircle = false;
    _rasterizationValid = false;
    _circleRadius = 0.0;
    _innerRadius = 0.0;
    _outerRadius = 0.0;
    _rasterizedPoints.fill(false);
}

void MyCanvas::resetBestFit()
{
    _bestFitValid = false;
    _fitRadius = 0.0;
    _bestFitPoints.fill(false);
}

void MyCanvas::rasterizeCircle()
{
    _rasterizedPoints.fill(false);
    _rasterizationValid = true;

    const double spacing = kGridExtent / (kGridSize - 1);
    const double tolerance = spacing * 0.5;
    double nearestDelta = std::numeric_limits<double>::max();
    int nearestPoint = -1;
    _innerRadius = std::numeric_limits<double>::max();
    _outerRadius = 0.0;

    for (int i = 0; i < kGridPointCount; ++i) {
        GridPoint point = gridPoint(i);
        const double pointRadius = distance(_circleCenterX, _circleCenterY,
                                            point.x, point.y);
        const double delta = std::abs(pointRadius - _circleRadius);

        if (delta <= tolerance) {
            _rasterizedPoints[i] = true;
            _innerRadius = std::min(_innerRadius, pointRadius);
            _outerRadius = std::max(_outerRadius, pointRadius);
        }

        if (delta < nearestDelta) {
            nearestDelta = delta;
            nearestPoint = i;
        }
    }

    if (nearestPoint >= 0 && _innerRadius == std::numeric_limits<double>::max()) {
        _rasterizedPoints[nearestPoint] = true;
        GridPoint point = gridPoint(nearestPoint);
        const double pointRadius = distance(_circleCenterX, _circleCenterY,
                                            point.x, point.y);
        _innerRadius = pointRadius;
        _outerRadius = pointRadius;
    }
}

void MyCanvas::calculateBestFitCircle()
{
    double sumX = 0.0;
    double sumY = 0.0;
    int selectedCount = 0;

    for (int i = 0; i < kGridPointCount; ++i) {
        if (_bestFitPoints[i]) {
            GridPoint point = gridPoint(i);
            sumX += point.x;
            sumY += point.y;
            ++selectedCount;
        }
    }

    if (selectedCount < 3) {
        _bestFitValid = false;
        std::cout << "Select at least three grid points." << std::endl;
        return;
    }

    const double meanX = sumX / selectedCount;
    const double meanY = sumY / selectedCount;
    double sumU2 = 0.0;
    double sumUV = 0.0;
    double sumV2 = 0.0;
    double sumUZ = 0.0;
    double sumVZ = 0.0;
    double sumZ = 0.0;

    for (int i = 0; i < kGridPointCount; ++i) {
        if (!_bestFitPoints[i]) {
            continue;
        }

        GridPoint point = gridPoint(i);
        const double u = point.x - meanX;
        const double v = point.y - meanY;
        const double z = u * u + v * v;
        sumU2 += u * u;
        sumUV += u * v;
        sumV2 += v * v;
        sumUZ += u * z;
        sumVZ += v * z;
        sumZ += z;
    }

    const double determinant = sumU2 * sumV2 - sumUV * sumUV;
    const double determinantTolerance =
        1.0e-12 * (std::abs(sumU2 * sumV2) + 1.0);
    if (std::abs(determinant) <= determinantTolerance) {
        _bestFitValid = false;
        std::cout << "Selected points are collinear." << std::endl;
        return;
    }

    const double coefficientA =
        (sumUZ * sumV2 - sumVZ * sumUV) / determinant;
    const double coefficientB =
        (sumU2 * sumVZ - sumUV * sumUZ) / determinant;
    const double centerOffsetX = coefficientA * 0.5;
    const double centerOffsetY = coefficientB * 0.5;
    const double constant = sumZ / selectedCount;
    const double radiusSquared =
        centerOffsetX * centerOffsetX + centerOffsetY * centerOffsetY + constant;

    if (radiusSquared < 0.0 || !std::isfinite(radiusSquared)) {
        _bestFitValid = false;
        std::cout << "Unable to calculate a valid circle." << std::endl;
        return;
    }

    _fitCenterX = meanX + centerOffsetX;
    _fitCenterY = meanY + centerOffsetY;
    _fitRadius = std::sqrt(radiusSquared);
    _bestFitValid = true;
}

void MyCanvas::toggleGridPoint(int x, int y)
{
    const int index = nearestGridPoint(x, y);
    if (index >= 0) {
        _bestFitPoints[index] = !_bestFitPoints[index];
        _bestFitValid = false;
    }
}

int MyCanvas::nearestGridPoint(int x, int y) const
{
    const double logicalY = y;
    const double spacing = kGridExtent / (kGridSize - 1);
    const double maximumDistance = spacing * 0.5;
    double nearestDistance = std::numeric_limits<double>::max();
    int nearestIndex = -1;

    for (int i = 0; i < kGridPointCount; ++i) {
        GridPoint point = gridPoint(i);
        const double currentDistance =
            distance(x, logicalY, point.x, point.y);
        if (currentDistance < nearestDistance) {
            nearestDistance = currentDistance;
            nearestIndex = i;
        }
    }

    return nearestDistance <= maximumDistance ? nearestIndex : -1;
}

MyCanvas::GridPoint MyCanvas::gridPoint(int index) const
{
    return _gridPoints[index];
}

double MyCanvas::distance(double x0, double y0, double x1, double y1) const
{
    const double dx = x1 - x0;
    const double dy = y1 - y0;
    return std::sqrt(dx * dx + dy * dy);
}
