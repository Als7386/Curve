#pragma once
#include "ICurves.h"
#include <vector>

class NaturalSpline : public ICurves
{
public:
    NaturalSpline();
    virtual ~NaturalSpline();

    // ICurveStrategy 인터페이스 구현
    virtual void Draw(IRenderer* renderer, const std::vector<CPoint>& points) override;

private:
    // 스플라인 계수 저장을 위한 구조체 
    struct SplineCoeffs {
        std::vector<double> a; // 상수항
        std::vector<double> b; // 1차 계수
        std::vector<double> c; // 2차 계수
        std::vector<double> d; // 3차 계수
    };

    // 1차원 배열에 대해 자연 스플라인 계수를 계산함수
    SplineCoeffs CalculateSpline(const std::vector<int>& values);
};