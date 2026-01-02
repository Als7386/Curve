#include "pch.h"
#include "BezierCurve.h"
#include <cmath>

BezierCurve::BezierCurve() {}
BezierCurve::~BezierCurve() {}


CPoint BezierCurve::GetBezierPoint(double t, CPoint p0, CPoint p1, CPoint p2, CPoint p3)
{
    double u = 1 - t;
    double tt = t * t;
    double uu = u * u;
    double uuu = uu * u;
    double ttt = tt * t;

    double x = uuu * p0.x + 3 * uu * t * p1.x + 3 * u * tt * p2.x + ttt * p3.x;
    double y = uuu * p0.y + 3 * uu * t * p1.y + 3 * u * tt * p2.y + ttt * p3.y;

    return CPoint((int)x, (int)y);
}

// 실제 그리기 로직
void BezierCurve::Draw(IRenderer* renderer, const std::vector<CPoint>& points)
{
    if (points.size() < 4) return;

    for (size_t i = 0; i + 3 < points.size(); i += 3) {
        CPoint p0 = points[i];
        CPoint p1 = points[i + 1];
        CPoint p2 = points[i + 2];
        CPoint p3 = points[i + 3];

        CPoint prevPt = p0;
        double step = 0.005;

        for (double t = step; t <= 1.0; t += step) {
            CPoint currPt = GetBezierPoint(t, p0, p1, p2, p3);
            renderer->DrawLine(prevPt.x, prevPt.y, currPt.x, currPt.y, 0, 0, 255);
            prevPt = currPt;
        }
        renderer->DrawLine(prevPt.x, prevPt.y, p3.x, p3.y, 0, 0, 255);
    }
}