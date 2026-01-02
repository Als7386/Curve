#pragma once

#include <vector>
#include <atltypes.h>   // CPoint
#include "IRenderer.h"

// 모든 곡선 알고리즘의 부모 인터페이스
class ICurves {
public:
    virtual ~ICurves() {}
    // 렌더러와 제어점 목록을 받아 그림을 그림
    virtual void Draw(IRenderer* renderer, const std::vector<CPoint>& points) = 0;
};