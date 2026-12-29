#include "pch.h"

// ResourceCaptureDlg.cpp : implementation file
//

#include "framework.h"
#include "ResourceCapture.h"
#include "ResourceCaptureDlg.h"
#include "AboutDlg.h"
#include "afxdialogex.h"
#include "ResourceRegenerator.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif

// CResourceCaptureDlg dialog

CResourceCaptureDlg::CResourceCaptureDlg(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_RESOURCECAPTURE_DIALOG, pParent)
{
	m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
}

void CResourceCaptureDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);

	DDX_Control(pDX, IDC_CAPTUREBUTTON, m_captureButton);
	DDX_Text(pDX, IDC_RESOURCEOUTPUT, m_resourceOutput);
}

BEGIN_MESSAGE_MAP(CResourceCaptureDlg, CDialogEx)
	ON_WM_SYSCOMMAND()
	ON_WM_PAINT()
	ON_WM_QUERYDRAGICON()
	ON_NOTIFY(BCN_CAPTUREDWINDOW, IDC_CAPTUREBUTTON, &CResourceCaptureDlg::OnCapturedWindow)
END_MESSAGE_MAP()


// CResourceCaptureDlg message handlers

const HICON CResourceCaptureDlg::LoadIcon(DWORD iconId, const int iconWidth, const int iconHeight)
{
	HICON hIcon = nullptr;
	const HRESULT hr = ::LoadIconWithScaleDown(AfxGetResourceHandle(), MAKEINTRESOURCE(iconId), iconWidth, iconHeight, &hIcon);
	// TODO - Do something with hResult

	//const HICON hIcon = static_cast<HICON>(::LoadImage(AfxGetResourceHandle(), MAKEINTRESOURCE(iconId), IMAGE_ICON, iconWidth, iconHeight, LR_DEFAULTCOLOR));

	return hIcon;
}

BOOL CResourceCaptureDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// Add "About..." menu item to system menu.

	// IDM_ABOUTBOX must be in the system command range.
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

	// Set the icon for this dialog.  The framework does this automatically
	//  when the application's main window is not a dialog
	SetIcon(m_hIcon, TRUE);			// Set big icon
	SetIcon(m_hIcon, FALSE);		// Set small icon


	const int iconWidth = 48;
	const int iconHeight = 48;

	const HIMAGELIST hImageList = ImageList_Create(iconWidth, iconHeight, ILC_COLOR32 | ILC_MASK, 6, 0);

	const HICON hIconNormal = LoadIcon(IDI_CAPTUREBUTTONNORMAL, iconWidth, iconHeight);
	const HICON hIconHover = LoadIcon(IDI_CAPTUREBUTTONHOVER, iconWidth, iconHeight);
	const HICON hIconPressed = LoadIcon(IDI_CAPTUREBUTTONPRESSED, iconWidth, iconHeight);
	const HICON hIconDisabled = LoadIcon(IDI_CAPTUREBUTTONDISABLED, iconWidth, iconHeight);

	ImageList_AddIcon(hImageList, hIconNormal);
	ImageList_AddIcon(hImageList, hIconHover);
	ImageList_AddIcon(hImageList, hIconPressed);
	ImageList_AddIcon(hImageList, hIconDisabled);
	ImageList_AddIcon(hImageList, hIconNormal);

	BUTTON_IMAGELIST imageList = { };
	imageList.himl = hImageList;
	imageList.uAlign = BUTTON_IMAGELIST_ALIGN_CENTER;

	m_captureButton.SetImageList(&imageList);

	return TRUE;  // return TRUE  unless you set the focus to a control
}

void CResourceCaptureDlg::OnSysCommand(UINT nID, LPARAM lParam)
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

// If you add a minimize button to your dialog, you will need the code below
//  to draw the icon.  For MFC applications using the document/view model,
//  this is automatically done for you by the framework.

void CResourceCaptureDlg::OnPaint()
{
	if (IsIconic())
	{
		CPaintDC dc(this); // device context for painting

		SendMessage(WM_ICONERASEBKGND, reinterpret_cast<WPARAM>(dc.GetSafeHdc()), 0);

		// Center icon in client rectangle
		int cxIcon = GetSystemMetrics(SM_CXICON);
		int cyIcon = GetSystemMetrics(SM_CYICON);
		CRect rect;
		GetClientRect(&rect);
		int x = (rect.Width() - cxIcon + 1) / 2;
		int y = (rect.Height() - cyIcon + 1) / 2;

		// Draw the icon
		dc.DrawIcon(x, y, m_hIcon);
	}
	else
	{
		CDialogEx::OnPaint();
	}
}

// The system calls this function to obtain the cursor to display while the user drags
//  the minimized window.
HCURSOR CResourceCaptureDlg::OnQueryDragIcon()
{
	return static_cast<HCURSOR>(m_hIcon);
}

void CResourceCaptureDlg::OnCapturedWindow(NMHDR* pNMHDR, LRESULT* pResult)
{
	NMCAPTUREDWINDOW* notification = reinterpret_cast<NMCAPTUREDWINDOW *>(pNMHDR);

	const HWND capturedWindow = notification->capturedWindow;

	ResourceRegenerator generator;
	m_resourceOutput = generator.GenerateResourceFromHwnd(capturedWindow).c_str();
	UpdateData(FALSE);

	*pResult = 0;
}