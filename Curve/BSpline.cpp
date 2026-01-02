#include "pch.h"
#include "BSpline.h"

using namespace std;

BSpline::BSpline()
{
}

BSpline::~BSpline()
{
}

void BSpline::Draw(IRenderer* renderer, const std::vector<CPoint>& points)
{
    // B-Spline은 최소 4개의 점이 있어야 곡선이 정의됩니다.
    if (points.size() < 4) {
        // 점이 부족하면 단순히 직선으로 연결하여 보여줌 (Fallback)
        for (size_t i = 0; i + 1 < points.size(); ++i) {
            // 회색선 (200, 200, 200)
            renderer->DrawLine(points[i].x, points[i].y,
                points[i + 1].x, points[i + 1].y,
                200, 200, 200);
        }
        return;
    }

    // Uniform Cubic B-Spline 알고리즘
    // i번째 점부터 i+3번째 점까지(총 4개)를 사용하여 구간을 그림
    for (size_t i = 0; i + 3 < points.size(); ++i)
    {
        CPoint p0 = points[i];
        CPoint p1 = points[i + 1];
        CPoint p2 = points[i + 2];
        CPoint p3 = points[i + 3];

        // B-Spline 기저 행렬(Basis Matrix) 수식을 풀어쓴 계수 계산
        // 곡선 수식: P(t) = (1/6) * [t^3 t^2 t 1] * M * [P0 P1 P2 P3]^T

        // X 좌표 계수
        double ax = (-p0.x + 3 * p1.x - 3 * p2.x + p3.x) / 6.0;
        double bx = (3 * p0.x - 6 * p1.x + 3 * p2.x) / 6.0;
        double cx = (-3 * p0.x + 3 * p2.x) / 6.0;
        double dx = (p0.x + 4 * p1.x + p2.x) / 6.0;

        // Y 좌표 계수
        double ay = (-p0.y + 3 * p1.y - 3 * p2.y + p3.y) / 6.0;
        double by = (3 * p0.y - 6 * p1.y + 3 * p2.y) / 6.0;
        double cy = (-3 * p0.y + 3 * p2.y) / 6.0;
        double dy = (p0.y + 4 * p1.y + p2.y) / 6.0;

        // 시작점 (t=0 일 때의 위치는 dx, dy)
        CPoint prevPt((int)dx, (int)dy);

        // t를 0.0부터 1.0까지 증가시키며 곡선 그리기
        double step = 0.05; // 정밀도
        for (double t = step; t <= 1.0; t += step)
        {
            double t2 = t * t;
            double t3 = t2 * t;

            // 3차 다항식 계산
            int x = (int)(ax * t3 + bx * t2 + cx * t + dx);
            int y = (int)(ay * t3 + by * t2 + cy * t + dy);

            // 이전 점과 현재 점 연결 (파란색) -> renderer 사용
            renderer->DrawLine(prevPt.x, prevPt.y, x, y, 0, 0, 255);

            prevPt = CPoint(x, y);
        }

        // 부동 소수점 오차로 1.0에 정확히 도달하지 못할 수 있으므로, 
        // 구간의 끝점(t=1)을 강제로 계산하여 연결
        int endX = (int)(ax + bx + cx + dx);
        int endY = (int)(ay + by + cy + dy);

        renderer->DrawLine(prevPt.x, prevPt.y, endX, endY, 0, 0, 255);
    }
}