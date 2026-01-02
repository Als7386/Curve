#pragma once
#include "CCurveCanvas.h"
#include "GridCtrl.h" // 그리드 헤더 포함

// CCurveDlg 대화 상자
class CCurveDlg : public CDialogEx
{
// 생성입니다.
public:
	CCurveDlg(CWnd* pParent = nullptr);	// 표준 생성자입니다.

// 대화 상자 데이터입니다.
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_CURVE_DIALOG };
#endif

protected:
	HICON m_hIcon;
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual BOOL OnInitDialog();

	afx_msg void OnSysCommand(UINT nID, LPARAM lParam);
	afx_msg void OnPaint();
	afx_msg HCURSOR OnQueryDragIcon();

	DECLARE_MESSAGE_MAP()
	//	캔버스에서 점이 변경 되었을때 받는 메세지 WM_USER +1
	afx_msg LRESULT OnPointChanged(WPARAM wParam, LPARAM lParam);
	//	그리드에서 수정이 발생했을때 호출되는 함수
	afx_msg void OnGridEndEdit(NMHDR* pNotifyStruct, LRESULT* pResult);
	

public:
	//	컨트롤 변수
	CCurveCanvas m_canvas;
	CGridCtrl m_Grid;
	//	UI 이벤트 핸들러
	afx_msg void OnBnClickedBtnRandom();	// 랜덤 점 생성
	afx_msg void OnBnClickedBtnErase();		// 초기화
	//	라디오 버튼 핸들러 ( Radio1 ~ Radio3 )
	afx_msg void OnRangeRadioGroup1(UINT uID);	
	//	파일 입출력
	afx_msg void OnBnClickedBtnSave();
	afx_msg void OnBnClickedBtnLoad();
};
