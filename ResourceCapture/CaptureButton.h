#pragma once

class CCaptureButton : public CButton
{
public:
    CCaptureButton();
protected:
    afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
    afx_msg void OnMouseMove(UINT nFlags, CPoint point);
    afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
    afx_msg BOOL OnSetCursor(CWnd* pWnd, UINT nHitTest, UINT message);
    afx_msg void OnCaptureChanged(CWnd* pWnd);

    DECLARE_MESSAGE_MAP()
private:
    bool m_tracking = false;
    HCURSOR m_cursor = nullptr;
};

#define BCN_CAPTUREDWINDOW (0U - 100U)

struct NMCAPTUREDWINDOW
{
    NMHDR hdr;
    HWND capturedWindow;
};