
// CurveDlg.cpp: 구현 파일
//

#include "pch.h"
#include "framework.h"
#include "Curve.h"
#include "CurveDlg.h"
#include "afxdialogex.h"
#include <vector>

// 곡선 헤더파일 
#include "BezierCurve.h"
#include "NaturalSpline.h"
#include "BSpline.h"


#ifdef _DEBUG
#define new DEBUG_NEW
#endif

// 응용 프로그램 정보에 사용되는 CAboutDlg 대화 상자입니다.

class CAboutDlg : public CDialogEx
{
public:
	CAboutDlg();
// 대화 상자 데이터입니다.
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_ABOUTBOX };
#endif
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

// 구현입니다.
protected:
	DECLARE_MESSAGE_MAP()
};
CAboutDlg::CAboutDlg() : CDialogEx(IDD_ABOUTBOX)
{
}
void CAboutDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
}

BEGIN_MESSAGE_MAP(CAboutDlg, CDialogEx)
END_MESSAGE_MAP()

// CCurveDlg 대화 상자

CCurveDlg::CCurveDlg(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_CURVE_DIALOG, pParent)
{
	m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
}

void CCurveDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);

	DDX_Control(pDX, IDC_STATIC_CANVAS, m_canvas);
	// IDC_GRID와 m_Grid 변수를 연결
	DDX_Control(pDX, IDC_GRID, m_Grid);

}

BEGIN_MESSAGE_MAP(CCurveDlg, CDialogEx)
	ON_WM_SYSCOMMAND()
	ON_WM_PAINT()
	ON_WM_QUERYDRAGICON()
	ON_BN_CLICKED(IDC_BTN_RANDOM, &CCurveDlg::OnBnClickedBtnRandom)
	ON_BN_CLICKED(IDC_BTN_ERASE, &CCurveDlg::OnBnClickedBtnErase)
	ON_CONTROL_RANGE(BN_CLICKED, IDC_RADIO1, IDC_RADIO3, &CCurveDlg::OnRangeRadioGroup1)
	ON_MESSAGE(WM_USER + 1, &CCurveDlg::OnPointChanged)
	ON_BN_CLICKED(IDC_BTN_SAVE, &CCurveDlg::OnBnClickedBtnSave)
	ON_BN_CLICKED(IDC_BTN_LOAD, &CCurveDlg::OnBnClickedBtnLoad)
	ON_NOTIFY(GVN_ENDLABELEDIT, IDC_GRID, &CCurveDlg::OnGridEndEdit)
END_MESSAGE_MAP()


// CCurveDlg 메시지 처리기

BOOL CCurveDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	/*// 시스템 메뉴에 "정보..." 메뉴 항목을 추가합니다.

	// IDM_ABOUTBOX는 시스템 명령 범위에 있어야 합니다.
	ASSERT((IDM_ABOUTBOX & 0xFFF0) == IDM_ABOUTBOX);
	ASSERT(IDM_ABOUTBOX < 0xF000);

	CMenu* pSysMenu = GetSystemMenu(FALSE);
	if (pSysMenu != nullptr)
	{
		BOOL bNameValid;
		CString strAboutMenu;
		bNameValid = strAboutMenu.LoadString(IDS_ABOUTBOX);
		ASSERT(bNameValid);
		if (!strAboutMenu.IsEmpty())
		{
			pSysMenu->AppendMenu(MF_SEPARATOR);
			pSysMenu->AppendMenu(MF_STRING, IDM_ABOUTBOX, strAboutMenu);
		}
	}

	// 이 대화 상자의 아이콘을 설정합니다.  응용 프로그램의 주 창이 대화 상자가 아닐 경우에는
	//  프레임워크가 이 작업을 자동으로 수행합니다.
	SetIcon(m_hIcon, TRUE);			// 큰 아이콘을 설정합니다.
	SetIcon(m_hIcon, FALSE);		// 작은 아이콘을 설정합니다.

	// TODO: 여기에 추가 초기화 작업을 추가합니다.

	return TRUE;  // 포커스를 컨트롤에 설정하지 않으면 TRUE를 반환합니다.*/

	CheckRadioButton(IDC_RADIO1, IDC_RADIO3, IDC_RADIO1);
	
	// 캔버스에도 Bezier 선택
	m_canvas.SetCurve(new BezierCurve());

	// 그리드 크기 및 설정
	m_Grid.SetRowCount(2);			// 전체 행 개수
	m_Grid.SetColumnCount(5);		// 전체 열 개수
	m_Grid.SetFixedRowCount(1);		// 고정 행(헤더) 개수
	m_Grid.SetFixedColumnCount(1);	// 고정 열 개수

	// row를 크기에 맞춤
	//m_Grid.ExpandColumnsToFit();
	m_Grid.ExpandRowsToFit();

	// 헤더 텍스트 설정
	m_Grid.SetItemText(0, 1, _T("점 1"));
	m_Grid.SetItemText(0, 2, _T("점 2"));
	m_Grid.SetItemText(0, 3, _T("점 3"));
	m_Grid.SetItemText(0, 4, _T("점 4"));
	m_Grid.SetItemText(0, 4, _T("점 5"));
	m_Grid.SetItemText(1, 0, _T("좌표"));
	//	편집 가능 여부 설정
	m_Grid.SetEditable(TRUE);
	m_Grid.EnableSelection(TRUE);

	return TRUE;
}

void CCurveDlg::OnSysCommand(UINT nID, LPARAM lParam)
{
	if ((nID & 0xFFF0) == IDM_ABOUTBOX)
	{
		CAboutDlg dlgAbout;
		dlgAbout.DoModal();
	}
	else
	{
		CDialogEx::OnSysCommand(nID, lParam);
	}
}

// 대화 상자에 최소화 단추를 추가할 경우 아이콘을 그리려면
//  아래 코드가 필요합니다.  문서/뷰 모델을 사용하는 MFC 애플리케이션의 경우에는
//  프레임워크에서 이 작업을 자동으로 수행합니다.

void CCurveDlg::OnPaint()
{
	CDialogEx::OnPaint();
}

// 사용자가 최소화된 창을 끄는 동안에 커서가 표시되도록 시스템에서
//  이 함수를 호출합니다.
HCURSOR CCurveDlg::OnQueryDragIcon()
{
	return static_cast<HCURSOR>(m_hIcon);
}

LRESULT CCurveDlg::OnPointChanged(WPARAM wParam, LPARAM lParam)
{
	// 캔버스에서 최신 점 데이터 가져오기
	std::vector<CPoint> vecPoints = m_canvas.GetPoints();
	
	if ((int)vecPoints.size() < 5) {
		m_Grid.SetColumnCount(1);
		m_Grid.SetColumnCount(5);
	}
	else
		m_Grid.SetColumnCount((int)vecPoints.size() + 2);

	for (int i = 0; i < (int)vecPoints.size(); ++i)
	{
		CString strIndex;
		strIndex.Format(_T("점 %d"), i + 1);
		m_Grid.SetItemText(0, i + 1, strIndex);

		CString strCoord;
		strCoord.Format(_T("(%d, %d)"), vecPoints[i].x, vecPoints[i].y);
		m_Grid.SetItemText(1, i + 1, strCoord);
	}

	m_Grid.Refresh();


	return 0;
}



void CCurveDlg::OnBnClickedBtnRandom()	// 버튼 클릭시 랜덤으로 점 4 개 생성
{
	// Canvas의 사이즈 저장
	CRect rect;
	m_canvas.GetClientRect(&rect);
	int width = rect.Width();
	int height = rect.Height();
	if (width <= 0 || height <= 0) return;

	// 너비 높이 내에서 점 4개 생성 
	m_canvas.GenerateRandomPoints(width, height, 4);

	//표 갱신
	OnPointChanged(0, 0);
}

void CCurveDlg::OnBnClickedBtnErase()
{
	// 캔버스 데이터 비우기
	m_canvas.Clear();

	// 그리드 초기화	
	m_Grid.SetColumnCount(1);	//	데이터를 지운뒤
	m_Grid.SetColumnCount(5);	//	UI 유지를 위해 5개로 다시늘림

	// 그리드 화면 갱신
	m_Grid.Refresh();
}

void CCurveDlg::OnRangeRadioGroup1(UINT uID)
{
	ICurves* pNewSelected = nullptr;
	switch (uID)
	{
		case IDC_RADIO1:
			pNewSelected = new BezierCurve();
			break;
		case IDC_RADIO2:
			pNewSelected = new NaturalSpline();
			break;
		case IDC_RADIO3:
			pNewSelected = new BSpline();
			break;
	}
	if (pNewSelected != nullptr) {	// 메모리 해제는 캔버스 소멸자에서 처리됨
		m_canvas.SetCurve(pNewSelected);
	}
}


void CCurveDlg::OnBnClickedBtnSave()
{
	// 현재 캔버스의 점 정보 가져오기
	std::vector<CPoint> points = m_canvas.GetPoints();

	if (points.empty()) {
		AfxMessageBox(_T("저장할 곡선 정보(점)가 없습니다."));
		return;
	}

	// 파일 저장 대화상자 띄우기 (확장자 .txt)
	CFileDialog dlg(FALSE, _T("txt"), _T("curve_data.txt"),
		OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT,
		_T("Text Files (*.txt)|*.txt|All Files (*.*)|*.*||"), this);

	if (dlg.DoModal() == IDOK)
	{
		CStdioFile file;
		CFileException ex;

		// 파일 쓰기 모드로 열기
		if (file.Open(dlg.GetPathName(), CFile::modeCreate | CFile::modeWrite | CFile::typeText, &ex))
		{
			CString strLine;

			// 점의 개수만큼 반복하며 "x y" 형식으로 한 줄씩 쓰기
			for (const auto& pt : points)
			{
				strLine.Format(_T("%d %d\n"), pt.x, pt.y);
				file.WriteString(strLine);
			}

			file.Close();
			AfxMessageBox(_T("저장이 완료되었습니다."));
		}
		else
		{
			AfxMessageBox(_T("파일을 저장할 수 없습니다."));
		}
	}
}

void CCurveDlg::OnBnClickedBtnLoad()
{
	// 파일 열기 대화상자 띄우기
	CFileDialog dlg(TRUE, _T("txt"), NULL,
		OFN_HIDEREADONLY | OFN_FILEMUSTEXIST,
		_T("Text Files (*.txt)|*.txt|All Files (*.*)|*.*||"), this);

	if (dlg.DoModal() == IDOK)
	{
		CStdioFile file;
		CFileException ex;

		if (file.Open(dlg.GetPathName(), CFile::modeRead | CFile::typeText, &ex))
		{
			std::vector<CPoint> loadedPoints;
			CString strLine;

			// 파일 끝까지 한 줄씩 읽기
			while (file.ReadString(strLine))
			{
				int x = 0, y = 0;
				// 공백으로 구분된 숫자 2개를 읽어옴 (예: "100 200")
				if (_stscanf_s(strLine, _T("%d %d"), &x, &y) == 2)
				{
					loadedPoints.push_back(CPoint(x, y));
				}
			}
			file.Close();

			// 읽어온 데이터를 캔버스에 적용
			if (!loadedPoints.empty())
			{
				m_canvas.SetPoints(loadedPoints); // 캔버스 점 데이터 교체

				// 그리드 갱신 함수 호출 파일내용에 맞게 수정
				OnPointChanged(0, 0);

				AfxMessageBox(_T("파일을 성공적으로 불러왔습니다."));
			}
			else
			{
				AfxMessageBox(_T("파일에 유효한 좌표 데이터가 없습니다."));
			}
		}
		else
		{
			AfxMessageBox(_T("파일을 열 수 없습니다."));
		}
	}
}
void CCurveDlg::OnGridEndEdit(NMHDR* pNotifyStruct, LRESULT* pResult)
{
	NM_GRIDVIEW* pItem = (NM_GRIDVIEW*)pNotifyStruct;
	*pResult = 0;

	// 0행은 헤더이고 1행에만 데이터가 들어갔으므로 1행이 아니라면 종료
	if (pItem->iRow != 1) return;

	// 현재 캔버스의 점들을 가져옴
	std::vector<CPoint> points = m_canvas.GetPoints();


	// (iColumn - 1)이 벡터의 인덱스임 
	int nPointIndex = pItem->iColumn - 1;

	// 유효한 인덱스인지 확인
	if (nPointIndex >= 0 && nPointIndex < (int)points.size())
	{
		// 수정된 텍스트 가져오기
		CString strText = m_Grid.GetItemText(pItem->iRow, pItem->iColumn);

		int x = 0, y = 0;

		// 문자열 파싱 ( "(100, 200)" 형식에서 숫자 추출 )
		// 사용자가 "(100, 200)" 처럼 입력했다고 가정하고 파싱
		// 만약 사용자가 그냥 "100 200"만 쳐도 인식되게 하려면 포맷을 수정해야함
		// 여기서는 안전하게 괄호를 포함하여 읽습니다.
		if (_stscanf_s(strText, _T("(%d, %d)"), &x, &y) == 2 ||
			_stscanf_s(strText, _T("%d, %d"), &x, &y) == 2 ||    // 괄호 없이 쉼표만 쓴 경우
			_stscanf_s(strText, _T("%d %d"), &x, &y) == 2)       // 공백만 쓴 경우
		{
			// 점 데이터 업데이트
			points[nPointIndex].x = x;
			points[nPointIndex].y = y;

			m_canvas.SetPoints(points);// 캔버스에 변경된 점 적용
		}
	}
}