#include "pch.h" // MFC 프로젝트 필수
#include "NaturalSpline.h"
#include <cmath> // abs 등 수학 함수

using namespace std;

NaturalSpline::NaturalSpline()
{
}

NaturalSpline::~NaturalSpline()
{
}
NaturalSpline::SplineCoeffs NaturalSpline::CalculateSpline(const std::vector<int>& values)
{
    int n = (int)values.size() - 1;
    SplineCoeffs res;

    // a계수는 입력값 그대로 (S_i(0) = y_i)
    res.a.resize(n + 1);
    for (int i = 0; i <= n; ++i) res.a[i] = (double)values[i];

    res.b.resize(n);
    res.c.resize(n + 1);
    res.d.resize(n);

    if (n < 1) return res;

    // --- 2차 도함수(c)를 구하기 위한 연립방정식 풀이 (Thomas Algorithm) ---
    vector<double> l(n + 1);
    vector<double> mu(n + 1);
    vector<double> z(n + 1);

    // 1단계: Forward Sweep
    l[0] = 1.0;
    mu[0] = 0.0;
    z[0] = 0.0;

    for (int i = 1; i < n; ++i) {
        double rhs = 3.0 * (res.a[i + 1] - 2.0 * res.a[i] + res.a[i - 1]);
        l[i] = 4.0 - mu[i - 1];
        mu[i] = 1.0 / l[i];
        z[i] = (rhs - z[i - 1]) / l[i];
    }

    l[n] = 1.0;
    z[n] = 0.0;
    res.c[n] = 0.0; // 자연 경계 조건

    for (int j = n - 1; j >= 0; --j) {
        res.c[j] = z[j] - mu[j] * res.c[j + 1];

        res.b[j] = (res.a[j + 1] - res.a[j]) - (res.c[j + 1] + 2.0 * res.c[j]) / 3.0;
        res.d[j] = (res.c[j + 1] - res.c[j]) / 3.0;
    }

    return res;
}

void NaturalSpline::Draw(IRenderer* renderer, const std::vector<CPoint>& points)
{
    if (points.size() < 2) return;

    if (points.size() == 2) {
        renderer->DrawLine(points[0].x, points[0].y, points[1].x, points[1].y, 0, 0, 255);
        return;
    }

    int n = (int)points.size();
    vector<int> xPoints(n), yPoints(n);
    for (int i = 0; i < n; ++i) {
        xPoints[i] = points[i].x;
        yPoints[i] = points[i].y;
    }

    SplineCoeffs xSpline = CalculateSpline(xPoints);
    SplineCoeffs ySpline = CalculateSpline(yPoints);

    double step = 0.05;

    for (int i = 0; i < n - 1; ++i) {
        double currentX = xSpline.a[i];
        double currentY = ySpline.a[i];

        for (double t = 0; t <= 1.0; t += step) {
            double t2 = t * t;
            double t3 = t2 * t;

            double nextX = xSpline.a[i] + xSpline.b[i] * t + xSpline.c[i] * t2 + xSpline.d[i] * t3;
            double nextY = ySpline.a[i] + ySpline.b[i] * t + ySpline.c[i] * t2 + ySpline.d[i] * t3;

            renderer->DrawLine((int)currentX, (int)currentY, (int)nextX, (int)nextY, 0, 0, 255);

            currentX = nextX;
            currentY = nextY;
        }
        // 구간 끝점 연결
        renderer->DrawLine((int)currentX, (int)currentY, points[i + 1].x, points[i + 1].y, 0, 0, 255);
    }
}