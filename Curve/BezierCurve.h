#pragma once
#include "ICurves.h"

class BezierCurve : public ICurves
{
public:
    BezierCurve();
    virtual ~BezierCurve();

    // 인터페이스 구현
    virtual void Draw(IRenderer* renderer, const std::vector<CPoint>& points) override;

private:
    CPoint GetBezierPoint(double t, CPoint p0, CPoint p1, CPoint p2, CPoint p3);
};