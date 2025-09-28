// YY362View.h: CYY362View 类的接口
//

#pragma once

class CYY362View : public CScrollView
{
protected: // 仅从序列化创建
	CYY362View() noexcept;
	DECLARE_DYNCREATE(CYY362View)

	// 特性
public:
	CYY362Doc* GetDocument() const;

	// 操作
public:

	// 重写
public:
	virtual void OnDraw(CDC* pDC);  // 重写以绘制该视图
	virtual BOOL PreCreateWindow(CREATESTRUCT& cs);
protected:
	virtual void OnInitialUpdate(); // 构造后第一次调用
	virtual BOOL OnPreparePrinting(CPrintInfo* pInfo);
	virtual void OnBeginPrinting(CDC* pDC, CPrintInfo* pInfo);
	virtual void OnEndPrinting(CDC* pDC, CPrintInfo* pInfo);

	// 实现
public:
	virtual ~CYY362View();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

protected:
	CImage m_bmpImage;
	CImage m_bmpOriginal;
	// 生成的消息映射函数
protected:
	afx_msg void OnFilePrintPreview();
	afx_msg void OnRButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnContextMenu(CWnd* pWnd, CPoint point);
	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnImageToGrey();
	afx_msg void OnImageRestoreOriginal();
	afx_msg void OnViewBmp();
	afx_msg void OnFileSave();
	afx_msg void OnFileOpenFread24();
//bmp图像
private:
	BYTE* m_pBmpData = nullptr;         // fread 当前显示的数据（可修改）
	BYTE* m_pBmpOriginalData = nullptr; // fread 原始数据备份
	int   m_bmpWidth = 0;
	int   m_bmpHeight = 0;
	BOOL  m_bUseFread = FALSE;         // 标记当前是否 fread 模式
};


#ifndef _DEBUG  // YY362View.cpp 中的调试版本
inline CYY362Doc* CYY362View::GetDocument() const
{
	return reinterpret_cast<CYY362Doc*>(m_pDocument);
}
#endif

