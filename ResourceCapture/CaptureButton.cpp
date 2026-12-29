#include "pch.h"
#include "Resource.h"
#include "CaptureButton.h"


CCaptureButton::CCaptureButton()
{
    m_cursor = ::LoadCursor(AfxGetResourceHandle(), MAKEINTRESOURCE(IDC_CAPTURERETICULE));
}

BEGIN_MESSAGE_MAP(CCaptureButton, CButton)
    ON_WM_LBUTTONDOWN()
    ON_WM_MOUSEMOVE()
    ON_WM_LBUTTONUP()
    ON_WM_SETCURSOR()
    ON_WM_CAPTURECHANGED()
END_MESSAGE_MAP()

void CCaptureButton::OnLButtonDown(UINT nFlags, CPoint point)
{
    SetCapture();

    if (::GetCapture() != m_hWnd)
    {
        return;
    }

    m_tracking = true;

    if (m_cursor)
    {
        ::SetCursor(m_cursor);
    }

    SetState(TRUE);
}

void CCaptureButton::OnMouseMove(UINT nFlags, CPoint point)
{
    if (m_tracking)
    {
        if (m_cursor)
        {
            ::SetCursor(m_cursor);
        }

        return;
    }

    CButton::OnMouseMove(nFlags, point);
}

void CCaptureButton::OnLButtonUp(UINT nFlags, CPoint point)
{
    if (m_tracking)
    {
        m_tracking = false;
        SetState(FALSE);

        if (::GetCapture() == m_hWnd)
            ::ReleaseCapture();

        ClientToScreen(&point);

        const HWND capturedWindow = ::WindowFromPoint(point);

        if (capturedWindow != nullptr)
        {
            const NMCAPTUREDWINDOW notification{
                .hdr = {
                    .hwndFrom = m_hWnd,
                    .idFrom = static_cast<UINT_PTR>(GetDlgCtrlID()),
                    .code = BCN_CAPTUREDWINDOW,
                },
                .capturedWindow = capturedWindow,
            };

            GetParent()->SendMessage(WM_NOTIFY, notification.hdr.idFrom, reinterpret_cast<LPARAM>(&notification));
        }
        return;
    }
}

BOOL CCaptureButton::OnSetCursor(CWnd* pWnd, UINT nHitTest, UINT message)
{
    if (m_tracking && m_cursor)
    {
        ::SetCursor(m_cursor);
        return TRUE;
    }

    return CButton::OnSetCursor(pWnd, nHitTest, message);
}


void CCaptureButton::OnCaptureChanged(CWnd* pWnd)
{
	if (pWnd != this)
	{
        m_tracking = false;
        SetState(FALSE);
	}
}
