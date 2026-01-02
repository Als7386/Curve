#include "pch.h"
#include "CCurveCanvas.h"
#include "ICurves.h"
#include <vector>
#include <cmath>

using namespace std;

CCurveCanvas::CCurveCanvas()
    : m_pCurrentSelected(nullptr)
    , m_nDragIndex(-1)
    , m_nWidth(0)
    , m_nHeight(0)
    , m_nBytesPerLine(0)
    , m_bIsDragMoved(false)
{
}

CCurveCanvas::~CCurveCanvas()
{
    // 할당된 곡선이 있다면 해제 (메모리 누수 방지)
    if (m_pCurrentSelected != nullptr) {
        delete m_pCurrentSelected;
        m_pCurrentSelected = nullptr;
    }
}
BEGIN_MESSAGE_MAP(CCurveCanvas, CStatic)
    ON_WM_PAINT()
    ON_WM_LBUTTONDOWN()
    ON_WM_LBUTTONUP()
    ON_WM_MOUSEMOVE()
    ON_WM_ERASEBKGND()
END_MESSAGE_MAP()

void CCurveCanvas::SetCurve(ICurves* pStrategy)
{
    if (m_pCurrentSelected != nullptr) {
        delete m_pCurrentSelected;
    }
    m_pCurrentSelected = pStrategy;
    Invalidate();
}

void CCurveCanvas::OnPaint()
{
    CPaintDC dc(this);

    CRect rect;
    GetClientRect(&rect);

    int w = rect.Width();
    int h = rect.Height();

    if (w <= 0 || h <= 0) return;

    int rowSize = (w * 3 + 3) & ~3;// 4바이트 정렬을 위한 비트 마스킹, 이미지 한 줄의 메모리 크기를 4바이트 배수로 맞추기 위해서
    if (m_nWidth != w || m_nHeight != h || m_pixelBuffer.size() != rowSize * h) {
        m_nWidth = w;
        m_nHeight = h;
        m_nBytesPerLine = rowSize;
        m_pixelBuffer.resize(m_nBytesPerLine * m_nHeight);
    }
    ClearBuffer();


    
    for (size_t i = 0; i < m_vecPoints.size(); ++i) {
        DrawFilledRect(m_vecPoints[i].x - 3, m_vecPoints[i].y - 3, 6, 6);

    }

    if (m_pCurrentSelected != nullptr && m_vecPoints.size() >= 2) {
        m_pCurrentSelected->Draw(this, m_vecPoints);
    }

    // 완성된 버퍼를 화면에 전송
    BITMAPINFO bmi = { 0 };
    bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bmi.bmiHeader.biWidth = m_nWidth;
    bmi.bmiHeader.biHeight = -m_nHeight; // Top-down 방식
    bmi.bmiHeader.biPlanes = 1;
    bmi.bmiHeader.biBitCount = 24; // RGB
    bmi.bmiHeader.biCompression = BI_RGB;

    ::SetDIBitsToDevice(
        dc.GetSafeHdc(),
        0, 0, m_nWidth, m_nHeight,
        0, 0, 0, m_nHeight,
        m_pixelBuffer.data(),
        &bmi,
        DIB_RGB_COLORS
    );
}

// 브레젠험 직선 알고리즘 참고
void CCurveCanvas::DrawLine(int x1, int y1, int x2, int y2, BYTE r, BYTE g, BYTE b)
{
    int dx = abs(x2 - x1);
    int dy = abs(y2 - y1);
    int sx = (x1 < x2) ? 1 : -1;            // 1이면 오른쪽 -1이면 왼쪽
    int sy = (y1 < y2) ? 1 : -1;            // 1이면 아래쪽 -1이면 위쪽
    int err = dx - dy;                      // 오차값

    while (true) {
        PutPixel(x1, y1, r, g, b);          //  점찍기

        if (x1 == x2 && y1 == y2) break;    // 목표 지점 도착시 루프 종료
        int e2 = 2 * err;
        if (e2 > -dy) {
            err -= dy;
            x1 += sx;
        }
        if (e2 < dx) {
            err += dx;
            y1 += sy;
        }
    }
}


// 내부 그래픽 함수

void CCurveCanvas::PutPixel(int x, int y, BYTE r, BYTE g, BYTE b)
{
    if (x < 0 || x >= m_nWidth || y < 0 || y >= m_nHeight) return;

    // BGR 순서 Windows Bitmap 표준
    int offset = y * m_nBytesPerLine + x * 3;
    m_pixelBuffer[offset] = b;
    m_pixelBuffer[offset + 1] = g;
    m_pixelBuffer[offset + 2] = r;
}


void CCurveCanvas::ClearBuffer()
{
    // 흰색(255)으로 채움
    memset(m_pixelBuffer.data(), 255, m_pixelBuffer.size());
}

void CCurveCanvas::DrawFilledRect(int x, int y, int w, int h)
{
    BYTE color = 0; // Black
    for (int j = 0; j < h; ++j) {
        for (int i = 0; i < w; ++i) {
            PutPixel(x + i, y + j, color, color, color);
        }
    }
}

BOOL CCurveCanvas::OnEraseBkgnd(CDC* pDC)
{
    // 깜빡임 방지: OnPaint에서 전체를 덮어쓰므로 배경을 지울 필요 없음
    return TRUE;
}


// 이벤트 핸들러
void CCurveCanvas::OnLButtonDown(UINT nFlags, CPoint point)
{
    SetCapture();
    m_ptDownPos = point;       // 누른 위치 기억
    m_bIsDragMoved = false;    // 아직 안 움직임
    m_nDragIndex = -1;         // 인덱스 초기화

    // 기존 점을 클릭했는지 확인 충돌 테스트
    for (size_t i = 0; i < m_vecPoints.size(); ++i) {
        // 오차 범위 5픽셀
        if (abs(m_vecPoints[i].x - point.x) < 5 && abs(m_vecPoints[i].y - point.y) < 5) {
            m_nDragIndex = (int)i; // 점을 잡음
            return;
        }
    }

    // 빈 공간을 클릭했다면 -> 즉시 점 추가
    m_vecPoints.push_back(point);
    Invalidate();
    GetParent()->PostMessage(WM_USER + 1, 0, 0);
}

void CCurveCanvas::OnMouseMove(UINT nFlags, CPoint point)
{
    // 점을 잡고 있는 상태일 때
    if (m_nDragIndex != -1) {

        // 아직 드래그 판정이 안 났다면, 움직임 거리 체크
        if (!m_bIsDragMoved) {
            // 클릭 시 3픽셀 이상 움직여야 드래그로 인정
            if (abs(point.x - m_ptDownPos.x) > 3 || abs(point.y - m_ptDownPos.y) > 3) {
                m_bIsDragMoved = true; // 드래그 확정 
            }
        }

        // 드래그 확정되었다면 점 이동 실행
        if (m_bIsDragMoved) {
            CRect rect;
            GetClientRect(&rect);
            if (rect.PtInRect(point)) { // 화면 안에서만 이동
                m_vecPoints[m_nDragIndex] = point;
                Invalidate();
            }
        }
    }
}

void CCurveCanvas::OnLButtonUp(UINT nFlags, CPoint point)
{
    ReleaseCapture();

    // 점을 잡고 있었을 때
    if (m_nDragIndex != -1) {

        // 움직이지 않았다면 !m_bIsDragMoved -> 단순 클릭 -> 삭제
        if (!m_bIsDragMoved) {
            m_vecPoints.erase(m_vecPoints.begin() + m_nDragIndex);
            Invalidate();
            GetParent()->PostMessage(WM_USER + 1, 0, 0);
        }
        else {
            // 움직였다면 -> "이동 완료"
            // (이미 MouseMove에서 이동시켰으므로 최종 갱신만 알림)
            GetParent()->PostMessage(WM_USER + 1, 0, 0);
        }
    }

    m_nDragIndex = -1; // 선택 해제
}


void CCurveCanvas::SetPoints(const std::vector<CPoint>& points)
{
    m_vecPoints = points;
    Invalidate();
}

std::vector<CPoint> CCurveCanvas::GetPoints() const
{
    return m_vecPoints;
}

void CCurveCanvas::Clear()
{
    m_vecPoints.clear();
    Invalidate();
}

void CCurveCanvas::GenerateRandomPoints(int width, int height, int count)
{
    m_vecPoints.clear();
    srand((unsigned int)time(NULL));
    for (int i = 0; i < count; ++i) {
        int x = 20 + rand() % (width > 40 ? width - 40 : 1);
        int y = 20 + rand() % (height > 40 ? height - 40 : 1);
        m_vecPoints.push_back(CPoint(x, y));
    }
    Invalidate();
}