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
    struct GridPoint {
        float x;
        float y;
        bool selected;
    };

    enum Mode { RasterizationMode = 1, BestFitMode = 2 };

    void initializeGrid();
    void drawGrid();
    void resetRasterization();
    void updateDragRadius(int x, int y);
    void finishRasterization();
    void selectNearestGridPoint(int x, int y);
    bool fitBestCircle(double& centerX, double& centerY, double& radius) const;
    bool solve3x3(double matrix[3][4], double result[3]) const;

    std::vector<GridPoint> _grid;
    Mode _mode;
    bool _dragging;
    bool _hasRasterizedCircle;
    bool _hasFittedCircle;
    float _centerX;
    float _centerY;
    float _radius;
    float _fitCenterX;
    float _fitCenterY;
    float _fitRadius;
    float _innerRadius;
    float _outerRadius;
    float _gridSpacing;
};

#endif // MyCanvas_h
