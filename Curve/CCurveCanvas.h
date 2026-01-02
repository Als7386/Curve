#pragma once
#include <vector>
#include "IRenderer.h"

class ICurves;

class CCurveCanvas : public CStatic, public IRenderer
{
public:
    CCurveCanvas();
    virtual ~CCurveCanvas();

    // 다이얼로그에서 선택한 곡선
    void SetCurve(ICurves* pSelected);

    // --- 데이터 관리 ---
    void SetPoints(const std::vector<CPoint>& points);
    std::vector<CPoint> GetPoints() const;
    void Clear();
    void GenerateRandomPoints(int width, int height, int count);

    // IRenderer 인터페이스 구현
    // 상속받은 클래스들이 이 함수를 통해 캔버스에 선을 그림
    virtual void DrawLine(int x1, int y1, int x2, int y2, BYTE r, BYTE g, BYTE b) override;

protected:
    DECLARE_MESSAGE_MAP()
    afx_msg void OnPaint();
    afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
    afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
    afx_msg void OnMouseMove(UINT nFlags, CPoint point);
    afx_msg BOOL OnEraseBkgnd(CDC* pDC); // 깜빡임 방지용

private:
    std::vector<CPoint> m_vecPoints;    // 제어점 저장
    ICurves* m_pCurrentSelected;        // 현재 선택된 곡선 알고리즘

    // 마우스 조작 관련
    CPoint m_ptDownPos;                 // 마우스를 처음 누른 위치
    int m_nDragIndex;                   // 현재 드래그 중인 점의 인덱스
    bool m_bIsDragMoved;                // 실제로 드래그 이동이 발생했는지 여부

    // 더블 버퍼링 관련
    int m_nWidth;
    int m_nHeight;
    int m_nBytesPerLine;
    std::vector<BYTE> m_pixelBuffer;    // RGB 픽셀 데이터

    // 그리기 함수
    void ClearBuffer();                                     // 배경 지우기
    void PutPixel(int x, int y, BYTE r, BYTE g, BYTE b);    // 점 찍기 (DrawLine 내부에서 사용)
    void DrawFilledRect(int x, int y, int w, int h);        // 제어점 그리기
};