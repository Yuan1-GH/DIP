// YY362View.h: CYY362View 类的接口
//

#pragma once
#include <vector>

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
	afx_msg bool GetPixelRGB(int x, int y, BYTE& r, BYTE& g, BYTE& b);
	afx_msg void OnImageToGrey();
	afx_msg void OnFileSave();
	afx_msg void OnFileOpenFread();
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void ComputeHistogram(
		std::vector<int>& histR,
		std::vector<int>& histG,
		std::vector<int>& histB,
		bool& isGray);
	afx_msg void OnHistogram();
	afx_msg void OnHistEqualization();
	//反色
	afx_msg void OnLinearInvert();  // 反色
	afx_msg void OnLinearContrast(); // 线性拉伸（对比度增强）
	//bmp图像
private:
	BYTE* m_pBmpData = nullptr;         // fread 当前显示的数据（可修改）
	BYTE* m_pBmpOriginalData = nullptr; // fread 原始数据备份
	int   m_bmpWidth = 0;
	int   m_bmpHeight = 0;
	BOOL  m_bUseFread = FALSE;  // 标记当前是否 fread 模式
	int   m_biBitCount = 0;        // 位深（1/4/8/24）
	RGBQUAD* m_pPalette = nullptr; // 调色板指针（仅低位图使用）

#pragma pack(push,1) // 保证字节对齐
	typedef struct {
		unsigned short bfType;      // 文件类型，必须是 "BM" (0x4D42)
		unsigned int   bfSize;      // 文件大小
		unsigned short bfReserved1; // 保留
		unsigned short bfReserved2; // 保留
		unsigned int   bfOffBits;   // 图像数据偏移
	} BITMAPFILEHEADER_MY;
	typedef struct {
		unsigned int   biSize;          // 信息头大小
		int            biWidth;         // 宽度
		int            biHeight;        // 高度
		unsigned short biPlanes;        // 平面数，必须为1
		unsigned short biBitCount;      // 位数（24表示真彩）
		unsigned int   biCompression;   // 压缩
		unsigned int   biSizeImage;     // 图像大小
		int            biXPelsPerMeter; // 水平分辨率
		int            biYPelsPerMeter; // 垂直分辨率
		unsigned int   biClrUsed;       // 使用的颜色数
		unsigned int   biClrImportant;  // 重要颜色数
	} BITMAPINFOHEADER_MY;
#pragma pack(pop)
private:
	CPoint m_clickPoint;   // 鼠标点击坐标
};





#ifndef _DEBUG  // YY362View.cpp 中的调试版本
inline CYY362Doc* CYY362View::GetDocument() const
{
	return reinterpret_cast<CYY362Doc*>(m_pDocument);
}
#endif

