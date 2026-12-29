
// ResourceCaptureDlg.h : header file
//

#pragma once

#include "CaptureButton.h"

// CResourceCaptureDlg dialog
class CResourceCaptureDlg : public CDialogEx
{
// Construction
public:
	CResourceCaptureDlg(CWnd* pParent = nullptr);	// standard constructor

// Dialog Data
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_RESOURCECAPTURE_DIALOG };
#endif

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);	// DDX/DDV support


// Implementation
protected:
	HICON m_hIcon;
	CCaptureButton m_captureButton;
	CString m_resourceOutput;

	// Generated message map functions
	virtual BOOL OnInitDialog();
	afx_msg void OnSysCommand(UINT nID, LPARAM lParam);
	afx_msg void OnPaint();
	afx_msg HCURSOR OnQueryDragIcon();
	void OnCapturedWindow(NMHDR* pNMHDR, LRESULT* pResult);
	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnBnClickedButton1();

private:
	static const HICON LoadIcon(DWORD iconId, const int iconWidth, const int iconHeight);
};
