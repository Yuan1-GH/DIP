#include "pch.h"
#include "YY362.h"
#include "CHistogramDlg.h"
#include "afxdialogex.h"

IMPLEMENT_DYNAMIC(CHistogramDlg, CDialogEx)

CHistogramDlg::CHistogramDlg(const std::vector<int>& r,
    const std::vector<int>& g,
    const std::vector<int>& b,
    bool isGray,
    CWnd* pParent)
    : CDialogEx(IDD_HISTOGRAM_DLG, pParent),
    m_histR(r), m_histG(g), m_histB(b),
    m_isGray(isGray), m_selectedChannel(0)
{
}

void CHistogramDlg::DoDataExchange(CDataExchange* pDX)
{
    CDialogEx::DoDataExchange(pDX);
}

BEGIN_MESSAGE_MAP(CHistogramDlg, CDialogEx)
    ON_WM_PAINT()
    ON_CBN_SELCHANGE(IDC_COMBO_CHANNEL, &CHistogramDlg::OnSelChangeChannel)
END_MESSAGE_MAP()

BOOL CHistogramDlg::OnInitDialog()
{
    CDialogEx::OnInitDialog();
    SetWindowText(_T("RGB直方图分析窗口"));

    CComboBox* combo = (CComboBox*)GetDlgItem(IDC_COMBO_CHANNEL);
    combo->AddString(_T("Red"));
    combo->AddString(_T("Green"));
    combo->AddString(_T("Blue"));
    combo->AddString(_T("Gray"));
    combo->SetCurSel(m_isGray ? 3 : 0);

    return TRUE;
}

void CHistogramDlg::OnSelChangeChannel()
{
    CComboBox* combo = (CComboBox*)GetDlgItem(IDC_COMBO_CHANNEL);
    m_selectedChannel = combo->GetCurSel();
    Invalidate(); // 触发重绘
}

void CHistogramDlg::OnPaint()
{
    CPaintDC dc(this);
    CRect rect;
    GetDlgItem(IDC_STATIC_HISTO)->GetWindowRect(&rect);
    ScreenToClient(&rect);
    dc.FillSolidRect(rect, RGB(255, 255, 255));
    DrawHistogram(&dc, rect);
}

void CHistogramDlg::DrawHistogram(CDC* pDC, CRect rect)
{
    const std::vector<int>* hist = nullptr;
    COLORREF color = RGB(0, 0, 0);

    if (m_isGray || m_selectedChannel == 3) {
        hist = &m_histR;
        color = RGB(128, 128, 128);
    }
    else if (m_selectedChannel == 0) {
        hist = &m_histR; color = RGB(255, 0, 0);
    }
    else if (m_selectedChannel == 1) {
        hist = &m_histG; color = RGB(0, 255, 0);
    }
    else if (m_selectedChannel == 2) {
        hist = &m_histB; color = RGB(0, 0, 255);
    }

    if (!hist) return;

    int maxVal = *std::max_element(hist->begin(), hist->end());
    if (maxVal == 0) return;

    int w = rect.Width();
    int h = rect.Height();
    double binWidth = (double)w / 256.0;

    CBrush brush(color);
    CPen pen(PS_NULL, 0, color);

    CPen* oldPen = pDC->SelectObject(&pen);
    CBrush* oldBrush = pDC->SelectObject(&brush);

    for (int i = 0; i < 256; ++i)
    {
        int barHeight = (int)((*hist)[i] * (h - 5) / (double)maxVal);
        int x1 = rect.left + (int)(i * binWidth);
        int x2 = rect.left + (int)((i + 1) * binWidth);
        int y1 = rect.bottom - barHeight;
        pDC->Rectangle(x1, y1, x2, rect.bottom);
    }

    pDC->SelectObject(oldPen);
    pDC->SelectObject(oldBrush);
}