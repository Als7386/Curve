#pragma once
#include "ICurves.h" // 변경된 인터페이스 이름 반영
#include <vector>

// B-Spline 알고리즘 클래스
class BSpline : public ICurves
{
public:
    BSpline();
    virtual ~BSpline();

    // ICurves 인터페이스 구현
    virtual void Draw(IRenderer* renderer, const std::vector<CPoint>& points) override;
};