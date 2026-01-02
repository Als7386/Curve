#pragma once
#include <afxwin.h>	//	BYTE, CPoint

/*
	그리기 기능을 제공하는 인터페이스
*/
class IRenderer {
public:
	virtual ~IRenderer() {}
	virtual void DrawLine(int x1, int y1, int x2, int y2, BYTE r, BYTE g, BYTE b) = 0;
};
