#pragma once
#include <vector>

class CHistogramDlg : public CDialogEx
{
    DECLARE_DYNAMIC(CHistogramDlg)

public:
    CHistogramDlg(const std::vector<int>& r,
        const std::vector<int>& g,
        const std::vector<int>& b,
        bool isGray,
        CWnd* pParent = nullptr);

    enum { IDD = IDD_HISTOGRAM_DLG };

protected:
    virtual void DoDataExchange(CDataExchange* pDX);
    virtual BOOL OnInitDialog();
    afx_msg void OnPaint();
    afx_msg void OnSelChangeChannel();

    DECLARE_MESSAGE_MAP()

private:
    std::vector<int> m_histR, m_histG, m_histB;
    bool m_isGray;
    int m_selectedChannel; // 0:R, 1:G, 2:B, 3:Gray
    void DrawHistogram(CDC* pDC, CRect rect);
public:
    afx_msg void OnStnClickedText1();
};
