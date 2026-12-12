
#include "MyCanvas.h"
#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <iostream>
#include <limits>

namespace {
    const int GRID_COUNT = 20;
    const float GRID_MARGIN = 20.0f;

    const GLubyte GREY = 145;

    const GLubyte BLUE_R = 25;
    const GLubyte BLUE_G = 95;
    const GLubyte BLUE_B = 235;

    const GLubyte RED_R = 220;
    const GLubyte RED_G = 35;
    const GLubyte RED_B = 35;
}

MyCanvas::MyCanvas()
    : _mode(RasterizationMode),
    _dragging(false),
    _hasRasterizedCircle(false),
    _hasFittedCircle(false),
    _centerX(0.0f),
    _centerY(0.0f),
    _radius(0.0f),
    _fitCenterX(0.0f),
    _fitCenterY(0.0f),
    _fitRadius(0.0f),
    _innerRadius(0.0f),
    _outerRadius(0.0f),
    _gridSpacing(0.0f)
{
}

MyCanvas::~MyCanvas()
{
}

void MyCanvas::initializeGrid()
{
    _grid.clear();

    const float usableWidth =
        static_cast<float>(_width) - 2.0f * GRID_MARGIN;

    const float usableHeight =
        static_cast<float>(_height) - 2.0f * GRID_MARGIN;

    const float stepX = usableWidth / (GRID_COUNT - 1);
    const float stepY = usableHeight / (GRID_COUNT - 1);

    _gridSpacing = std::min(stepX, stepY);

    for (int row = 0; row < GRID_COUNT; ++row) {
        for (int col = 0; col < GRID_COUNT; ++col) {

            GridPoint point;

            point.x = GRID_MARGIN + col * stepX;
            point.y = GRID_MARGIN + row * stepY;

            point.selected = false;

            _grid.push_back(point);
        }
    }
}

void MyCanvas::drawGrid()
{
    for (std::size_t i = 0; i < _grid.size(); ++i) {

        const GridPoint& point = _grid[i];

        if (point.selected) {
            drawPoint(
                static_cast<GLint>(std::floor(point.x + 0.5f)),
                static_cast<GLint>(std::floor(point.y + 0.5f)),
                BLUE_R, BLUE_G, BLUE_B
            );
        }
        else {
            drawPoint(
                static_cast<GLint>(std::floor(point.x + 0.5f)),
                static_cast<GLint>(std::floor(point.y + 0.5f)),
                GREY, GREY, GREY
            );
        }
    }
}

void MyCanvas::display()
{
    clear();

    if (_grid.empty())
        initializeGrid();

    drawGrid();

    // Problem 1: Circle rasterization.
    if (_mode == RasterizationMode &&
        (_dragging || _hasRasterizedCircle)) {

        glLineWidth(3.0f);

        drawCircle(
            static_cast<GLint>(_centerX + 0.5f),
            static_cast<GLint>(_centerY + 0.5f),
            static_cast<GLuint>(std::max(0.0f, _radius + 0.5f)),
            BLUE_R, BLUE_G, BLUE_B
        );

        if (_hasRasterizedCircle) {

            glLineWidth(1.3f);

            // Inner red circle.
            drawCircle(
                static_cast<GLint>(_centerX + 0.5f),
                static_cast<GLint>(_centerY + 0.5f),
                static_cast<GLuint>(_innerRadius + 0.5f),
                RED_R, RED_G, RED_B
            );

            // Outer red circle.
            drawCircle(
                static_cast<GLint>(_centerX + 0.5f),
                static_cast<GLint>(_centerY + 0.5f),
                static_cast<GLuint>(_outerRadius + 0.5f),
                RED_R, RED_G, RED_B
            );
        }

        glLineWidth(1.3f);
    }

    // Problem 2: Best-fit circle.
    if (_mode == BestFitMode && _hasFittedCircle) {

        glLineWidth(2.5f);

        drawCircle(
            static_cast<GLint>(_fitCenterX + 0.5f),
            static_cast<GLint>(_fitCenterY + 0.5f),
            static_cast<GLuint>(_fitRadius + 0.5f),
            RED_R, RED_G, RED_B
        );

        glLineWidth(1.3f);
    }

    swapBuffers();
}

void MyCanvas::resetRasterization()
{
    for (std::size_t i = 0; i < _grid.size(); ++i)
        _grid[i].selected = false;

    _hasRasterizedCircle = false;

    _radius = 0.0f;
    _innerRadius = 0.0f;
    _outerRadius = 0.0f;
}

void MyCanvas::updateDragRadius(int x, int y)
{
    const double dx = static_cast<double>(x) - _centerX;
    const double dy = static_cast<double>(y) - _centerY;

    _radius = static_cast<float>(
        std::sqrt(dx * dx + dy * dy)
        );
}

void MyCanvas::finishRasterization()
{
    if (_radius <= 0.5f) {
        _hasRasterizedCircle = false;
        return;
    }

    const float tolerance = _gridSpacing * 0.5f;

    float minDistance = std::numeric_limits<float>::max();
    float maxDistance = 0.0f;

    int selectedCount = 0;

    for (std::size_t i = 0; i < _grid.size(); ++i) {

        GridPoint& point = _grid[i];

        const float dx = point.x - _centerX;
        const float dy = point.y - _centerY;

        const float distance =
            std::sqrt(dx * dx + dy * dy);

        const float radialError =
            std::fabs(distance - _radius);

        point.selected = (radialError <= tolerance);

        if (point.selected) {

            ++selectedCount;

            minDistance = std::min(minDistance, distance);
            maxDistance = std::max(maxDistance, distance);
        }
    }

    _hasRasterizedCircle = (selectedCount > 0);

    if (_hasRasterizedCircle) {

        _innerRadius = minDistance;
        _outerRadius = maxDistance;

        std::cout
            << "Rasterized circle successfully.\n";

        std::cout
            << "Highlighted grid points: "
            << selectedCount << std::endl;
    }
    else {

        _innerRadius = 0.0f;
        _outerRadius = 0.0f;

        std::cout
            << "No grid points fell within the circumference tolerance. "
            << "Try a larger circle.\n";
    }
}

void MyCanvas::selectNearestGridPoint(int x, int y)
{
    std::size_t nearest = _grid.size();

    float bestDistanceSquared =
        std::numeric_limits<float>::max();

    for (std::size_t i = 0; i < _grid.size(); ++i) {

        const float dx = _grid[i].x - x;
        const float dy = _grid[i].y - y;

        const float distanceSquared =
            dx * dx + dy * dy;

        if (distanceSquared < bestDistanceSquared) {

            bestDistanceSquared = distanceSquared;
            nearest = i;
        }
    }

    const float hitRadius = _gridSpacing * 0.65f;

    if (nearest < _grid.size() &&
        bestDistanceSquared <= hitRadius * hitRadius) {

        _grid[nearest].selected =
            !_grid[nearest].selected;

        _hasFittedCircle = false;

        int count = 0;

        for (std::size_t i = 0; i < _grid.size(); ++i) {
            if (_grid[i].selected)
                ++count;
        }

        std::cout
            << "Selected grid points: "
            << count << std::endl;
    }
}

// Gaussian elimination with partial pivoting.
bool MyCanvas::solve3x3(
    double matrix[3][4],
    double result[3]) const
{
    double scale = 0.0;

    for (int r = 0; r < 3; ++r) {
        for (int c = 0; c < 3; ++c) {

            scale = std::max(
                scale,
                std::fabs(matrix[r][c])
            );
        }
    }

    if (scale == 0.0 || !std::isfinite(scale))
        return false;

    const double epsilon = scale * 1.0e-12;

    for (int column = 0; column < 3; ++column) {

        int pivot = column;

        for (int row = column + 1; row < 3; ++row) {

            if (std::fabs(matrix[row][column]) >
                std::fabs(matrix[pivot][column])) {

                pivot = row;
            }
        }

        if (std::fabs(matrix[pivot][column]) <= epsilon)
            return false;

        // Swap rows.
        if (pivot != column) {

            for (int c = 0; c < 4; ++c) {

                std::swap(
                    matrix[pivot][c],
                    matrix[column][c]
                );
            }
        }

        // Normalize pivot row.
        const double divisor = matrix[column][column];

        for (int c = 0; c < 4; ++c)
            matrix[column][c] /= divisor;

        // Eliminate other rows.
        for (int row = 0; row < 3; ++row) {

            if (row == column)
                continue;

            const double factor = matrix[row][column];

            for (int c = 0; c < 4; ++c) {

                matrix[row][c] -=
                    factor * matrix[column][c];
            }
        }
    }

    for (int i = 0; i < 3; ++i) {

        result[i] = matrix[i][3];

        if (!std::isfinite(result[i]))
            return false;
    }

    return true;
}

// Least-squares best-fit circle using normalized coordinates.
bool MyCanvas::fitBestCircle(
    double& centerX,
    double& centerY,
    double& radius) const
{
    // Step 1: Calculate the mean coordinates.
    double meanX = 0.0;
    double meanY = 0.0;

    int count = 0;

    for (std::size_t i = 0; i < _grid.size(); ++i) {

        if (!_grid[i].selected)
            continue;

        meanX += _grid[i].x;
        meanY += _grid[i].y;

        ++count;
    }

    if (count < 3) {

        std::cout
            << "Select at least 3 non-collinear points before pressing G.\n";

        return false;
    }

    meanX /= count;
    meanY /= count;

    // Step 2: Calculate the normalization scale.
    double normalizationScale = 0.0;

    for (std::size_t i = 0; i < _grid.size(); ++i) {

        if (!_grid[i].selected)
            continue;

        const double dx = _grid[i].x - meanX;
        const double dy = _grid[i].y - meanY;

        normalizationScale = std::max(
            normalizationScale,
            std::max(std::fabs(dx), std::fabs(dy))
        );
    }

    if (normalizationScale <= 1.0e-9 ||
        !std::isfinite(normalizationScale)) {

        std::cout
            << "Selected points have insufficient spread.\n";

        return false;
    }

    // Step 3: Accumulate normalized least-squares values.
    double sx = 0.0;
    double sy = 0.0;

    double sxx = 0.0;
    double syy = 0.0;
    double sxy = 0.0;

    double sz = 0.0;
    double sxz = 0.0;
    double syz = 0.0;

    for (std::size_t i = 0; i < _grid.size(); ++i) {

        if (!_grid[i].selected)
            continue;

        const double x =
            (_grid[i].x - meanX) / normalizationScale;

        const double y =
            (_grid[i].y - meanY) / normalizationScale;

        const double z = x * x + y * y;

        sx += x;
        sy += y;

        sxx += x * x;
        syy += y * y;
        sxy += x * y;

        sz += z;
        sxz += x * z;
        syz += y * z;
    }

    // Step 4: Construct normal equations.
    //
    // x*x + y*y + A*x + B*y + C = 0
    //
    // Unknown coefficient order: C, A, B.

    double matrix[3][4] = {

        {
            static_cast<double>(count),
            sx,
            sy,
            -sz
        },

        {
            sx,
            sxx,
            sxy,
            -sxz
        },

        {
            sy,
            sxy,
            syy,
            -syz
        }
    };

    double coefficients[3] = {
        0.0, 0.0, 0.0
    };

    if (!solve3x3(matrix, coefficients)) {

        std::cout
            << "Selected points are collinear or numerically unstable. "
            << "Choose points spread around a circle.\n";

        return false;
    }

    // Step 5: Extract coefficients in the correct order.
    const double C = coefficients[0];
    const double A = coefficients[1];
    const double B = coefficients[2];

    // Step 6: Calculate the normalized circle centre.
    const double localCenterX = -A / 2.0;
    const double localCenterY = -B / 2.0;

    const double radiusSquared =
        localCenterX * localCenterX +
        localCenterY * localCenterY - C;

    if (radiusSquared <= 1.0e-12 ||
        !std::isfinite(radiusSquared)) {

        std::cout
            << "The selected points do not define a valid circle.\n";

        return false;
    }

    // Step 7: Convert normalized coordinates to screen coordinates.
    centerX =
        meanX + normalizationScale * localCenterX;

    centerY =
        meanY + normalizationScale * localCenterY;

    radius =
        normalizationScale * std::sqrt(radiusSquared);

    if (!std::isfinite(centerX) ||
        !std::isfinite(centerY) ||
        !std::isfinite(radius)) {

        std::cout
            << "Invalid fitted circle values.\n";

        return false;
    }

    return true;
}

void MyCanvas::onMouseButton(
    int button,
    int state,
    int x,
    int y)
{
    if (button != GLUT_LEFT_BUTTON)
        return;

    if (_mode == RasterizationMode) {

        if (state == GLUT_DOWN) {

            resetRasterization();

            _centerX = static_cast<float>(x);
            _centerY = static_cast<float>(y);

            _dragging = true;
        }
        else if (state == GLUT_UP && _dragging) {

            updateDragRadius(x, y);

            _dragging = false;

            finishRasterization();
        }
    }
    else if (state == GLUT_DOWN) {

        selectNearestGridPoint(x, y);
    }

    refresh();
}

void MyCanvas::onMouseMotion(int x, int y)
{
    if (_mode == RasterizationMode && _dragging) {

        updateDragRadius(x, y);

        refresh();
    }
}

void MyCanvas::onKeyboard(
    unsigned char key,
    int,
    int)
{
    switch (key) {

    case 27:
        std::exit(0);
        break;

    case '1':

        _mode = RasterizationMode;
        _dragging = false;

        resetRasterization();

        std::cout
            << "Problem 1 - Circle Rasterization: click and drag.\n";

        break;

    case '2':

        _mode = BestFitMode;
        _dragging = false;

        _hasFittedCircle = false;

        for (std::size_t i = 0; i < _grid.size(); ++i)
            _grid[i].selected = false;

        std::cout
            << "Problem 2 - Best-Fit Circle: click points, G = fit, C = clear.\n";

        break;

    case 'g':
    case 'G':

        if (_mode == BestFitMode) {

            double cx = 0.0;
            double cy = 0.0;
            double r = 0.0;

            _hasFittedCircle =
                fitBestCircle(cx, cy, r);

            if (_hasFittedCircle) {

                _fitCenterX = static_cast<float>(cx);
                _fitCenterY = static_cast<float>(cy);
                _fitRadius = static_cast<float>(r);

                std::cout
                    << "Best-fit circle: center ("
                    << cx << ", " << cy
                    << "), radius " << r
                    << std::endl;
            }
        }

        break;

    case 'c':
    case 'C':

        for (std::size_t i = 0; i < _grid.size(); ++i)
            _grid[i].selected = false;

        _hasFittedCircle = false;

        std::cout
            << "Grid selection and fitted circle cleared.\n";

        break;

    default:
        break;
    }

    refresh();
}
