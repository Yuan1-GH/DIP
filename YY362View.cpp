// YY362View.cpp: CYY362View 类的实现
//

#include "pch.h"
#include "framework.h"
// SHARED_HANDLERS 可以在实现预览、缩略图和搜索筛选器句柄的
// ATL 项目中进行定义，并允许与该项目共享文档代码。
#ifndef SHARED_HANDLERS
#include "YY362.h"
#endif

#include "YY362Doc.h"
#include "YY362View.h"

#include <atlimage.h>

#ifdef _DEBUG
#define new DEBUG_NEW
#endif


// CYY362View

IMPLEMENT_DYNCREATE(CYY362View, CScrollView)

BEGIN_MESSAGE_MAP(CYY362View, CScrollView)
	// 标准打印命令
	ON_COMMAND(ID_FILE_PRINT, &CScrollView::OnFilePrint)
	ON_COMMAND(ID_FILE_PRINT_DIRECT, &CScrollView::OnFilePrint)
	ON_COMMAND(ID_FILE_PRINT_PREVIEW, &CYY362View::OnFilePrintPreview)


	ON_WM_CONTEXTMENU()
	ON_WM_RBUTTONUP()
	ON_COMMAND(ID_32772, &CYY362View::OnImageToGrey)
	ON_COMMAND(ID_32773, &CYY362View::OnImageRestoreOriginal)
	ON_COMMAND(ID_32780, &CYY362View::OnFileOpenFread)
	ON_COMMAND(ID_FILE_SAVE, &CYY362View::OnFileSave)
	
	ON_WM_LBUTTONDOWN()
END_MESSAGE_MAP()


// CYY362View 构造/析构

CYY362View::CYY362View() noexcept
{
	// TODO: 在此处添加构造代码

}

CYY362View::~CYY362View()
{
}

BOOL CYY362View::PreCreateWindow(CREATESTRUCT& cs)
{
	// TODO: 在此处通过修改
	//  CREATESTRUCT cs 来修改窗口类或样式

	return CScrollView::PreCreateWindow(cs);
}

// CYY362View 绘图

void CYY362View::OnDraw(CDC* pDC)
{
	CYY362Doc* pDoc = GetDocument();
	ASSERT_VALID(pDoc);
	if (!pDoc)
		return;

	if (m_bUseFread && m_pBmpData)
	{
		int colorCount = (m_biBitCount <= 8) ? (1 << m_biBitCount) : 0;
		int bmiSize = sizeof(BITMAPINFOHEADER) + colorCount * sizeof(RGBQUAD);

		// 动态分配足够大的 BITMAPINFO
		BITMAPINFO* pBMI = (BITMAPINFO*)new BYTE[bmiSize];
		ZeroMemory(pBMI, bmiSize);

		pBMI->bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
		pBMI->bmiHeader.biWidth = m_bmpWidth;
		pBMI->bmiHeader.biHeight = m_bmpHeight;
		pBMI->bmiHeader.biPlanes = 1;
		pBMI->bmiHeader.biBitCount = m_biBitCount;
		pBMI->bmiHeader.biCompression = BI_RGB;

		if (colorCount > 0 && m_pPalette)
			memcpy(pBMI->bmiColors, m_pPalette, colorCount * sizeof(RGBQUAD));

		::StretchDIBits(
			pDC->GetSafeHdc(),
			0, 0, m_bmpWidth, m_bmpHeight,
			0, 0, m_bmpWidth, m_bmpHeight,
			m_pBmpData,
			pBMI,
			DIB_RGB_COLORS,
			SRCCOPY
		);

		delete[](BYTE*)pBMI; // 释放
	}

	else if (m_bmpImage != nullptr)
	{
		m_bmpImage.Draw(pDC->GetSafeHdc(), 0, 0);
	}
}




void CYY362View::OnInitialUpdate()
{
//	CScrollView::OnInitialUpdate();

	// 加载 BMP 文件
	HRESULT hr = m_bmpImage.Load(_T("Samples/24位真彩.bmp")); // 替换为你的  文件名
	if (FAILED(hr)) {
		AfxMessageBox(_T("无法加载BMP图片"));
	}
	else {
		// 保存原始图像副本
		m_bmpOriginal.Destroy();
		m_bmpOriginal.Create(m_bmpImage.GetWidth(), m_bmpImage.GetHeight(), m_bmpImage.GetBPP());
		m_bmpImage.BitBlt(m_bmpOriginal.GetDC(), 0, 0);
		m_bmpOriginal.ReleaseDC();
	}

	// 设置滚动区域为图片大小
	CSize sizeTotal;
	sizeTotal.cx = m_bmpImage.GetWidth();
	sizeTotal.cy = m_bmpImage.GetHeight();
	SetScrollSizes(MM_TEXT, sizeTotal);

	// TODO: 计算此视图的合计大小
	//sizeTotal.cx = sizeTotal.cy = 100;
	//SetScrollSizes(MM_TEXT, sizeTotal);
}


// CYY362View 打印


void CYY362View::OnFilePrintPreview()
{
#ifndef SHARED_HANDLERS
	AFXPrintPreview(this);
#endif
}

BOOL CYY362View::OnPreparePrinting(CPrintInfo* pInfo)
{
	// 默认准备
	return DoPreparePrinting(pInfo);
}

void CYY362View::OnBeginPrinting(CDC* /*pDC*/, CPrintInfo* /*pInfo*/)
{
	// TODO: 添加额外的打印前进行的初始化过程
}

void CYY362View::OnEndPrinting(CDC* /*pDC*/, CPrintInfo* /*pInfo*/)
{
	// TODO: 添加打印后进行的清理过程
}

void CYY362View::OnRButtonUp(UINT /* nFlags */, CPoint point)
{
	ClientToScreen(&point);
	OnContextMenu(this, point);
}

void CYY362View::OnContextMenu(CWnd* /* pWnd */, CPoint point)
{
#ifndef SHARED_HANDLERS
	theApp.GetContextMenuManager()->ShowPopupMenu(IDR_POPUP_EDIT, point.x, point.y, this, TRUE);
#endif
}


// CYY362View 诊断

#ifdef _DEBUG
void CYY362View::AssertValid() const
{
	CScrollView::AssertValid();
}

void CYY362View::Dump(CDumpContext& dc) const
{
	CScrollView::Dump(dc);
}

CYY362Doc* CYY362View::GetDocument() const // 非调试版本是内联的
{
	ASSERT(m_pDocument->IsKindOf(RUNTIME_CLASS(CYY362Doc)));
	return (CYY362Doc*)m_pDocument;
}
#endif //_DEBUG


// CYY362View 消息处理程序

void CYY362View::OnImageToGrey() // 24位真彩
{
	if (m_bUseFread) {
		if (!m_pBmpData) return;

		int lineBytes = ((m_bmpWidth * 3 + 3) / 4) * 4;

		for (int y = 0; y < m_bmpHeight; ++y) {
			BYTE* pLine = m_pBmpData + y * lineBytes;
			for (int x = 0; x < m_bmpWidth; ++x) {
				BYTE* pPixel = pLine + x * 3; // BGR顺序
				BYTE b = pPixel[0];
				BYTE g = pPixel[1];
				BYTE r = pPixel[2];
				BYTE gray = static_cast<BYTE>(0.299 * r + 0.587 * g + 0.114 * b);
				pPixel[0] = gray;
				pPixel[1] = gray;
				pPixel[2] = gray;
			}
		}
		Invalidate();
	}
	else {
		// CImage逻辑
		if (m_bmpImage.IsNull()) return;

		int width = m_bmpImage.GetWidth();
		int height = m_bmpImage.GetHeight();

		for (int y = 0; y < height; ++y) {
			BYTE* pLine = (BYTE*)m_bmpImage.GetPixelAddress(0, y);
			for (int x = 0; x < width; ++x) {
				BYTE* pPixel = pLine + x * 3;
				BYTE b = pPixel[0];
				BYTE g = pPixel[1];
				BYTE r = pPixel[2];
				BYTE gray = static_cast<BYTE>(0.299 * r + 0.587 * g + 0.114 * b);
				pPixel[0] = gray;
				pPixel[1] = gray;
				pPixel[2] = gray;
			}
		}
		Invalidate();
	}
}


void CYY362View::OnImageRestoreOriginal()
{
	if (m_bUseFread) {
		if (!m_pBmpOriginalData || !m_pBmpData) return;

		int lineBytes = ((m_bmpWidth * 3 + 3) / 4) * 4;
		int dataSize = lineBytes * m_bmpHeight;
		memcpy(m_pBmpData, m_pBmpOriginalData, dataSize);

		Invalidate();
	}
	else {
		// CImage逻辑
		if (m_bmpOriginal.IsNull()) return;

		m_bmpImage.Destroy();
		m_bmpImage.Create(m_bmpOriginal.GetWidth(), m_bmpOriginal.GetHeight(), m_bmpOriginal.GetBPP());
		m_bmpOriginal.BitBlt(m_bmpImage.GetDC(), 0, 0);
		m_bmpImage.ReleaseDC();

		Invalidate();
	}
}

void CYY362View::OnFileOpenFread()
{
	CFileDialog dlg(TRUE, _T("bmp"), NULL, OFN_FILEMUSTEXIST, _T("Bitmap Files (*.bmp)|*.bmp||"));
	if (dlg.DoModal() != IDOK) return;

	FILE* fp = nullptr;
	_tfopen_s(&fp, dlg.GetPathName(), _T("rb"));
	if (!fp) return;

	// === 文件头 ===
	BITMAPFILEHEADER_MY fileHeader;
	fread(&fileHeader, sizeof(fileHeader), 1, fp);
	if (fileHeader.bfType != 0x4D42) {
		fclose(fp);
		AfxMessageBox(_T("不是有效的 BMP 文件"));
		return;
	}

	// === 信息头 ===
	BITMAPINFOHEADER_MY infoHeader;
	fread(&infoHeader, sizeof(infoHeader), 1, fp);

	m_biBitCount = infoHeader.biBitCount;
	if (m_biBitCount != 1 && m_biBitCount != 4 &&
		m_biBitCount != 8 && m_biBitCount != 24) {
		fclose(fp);
		AfxMessageBox(_T("只支持1/4/8/24位 BMP 文件"));
		return;
	}

	m_bmpWidth = infoHeader.biWidth;
	m_bmpHeight = abs(infoHeader.biHeight);

	// === 调色板读取 ===
	m_pPalette = nullptr;
	int paletteCount = 0;
	if (m_biBitCount <= 8) {
		paletteCount = 1 << m_biBitCount;
		m_pPalette = new RGBQUAD[paletteCount];
		fread(m_pPalette, sizeof(RGBQUAD), paletteCount, fp);
	}

	// === 内存准备 ===
	int lineBytes = ((m_bmpWidth * m_biBitCount + 31) / 32) * 4; // 按4字节对齐
	int dataSize = lineBytes * m_bmpHeight;

	if (m_pBmpData) { delete[] m_pBmpData; m_pBmpData = nullptr; }
	if (m_pBmpOriginalData) { delete[] m_pBmpOriginalData; m_pBmpOriginalData = nullptr; }

	m_pBmpData = new BYTE[dataSize];
	m_pBmpOriginalData = new BYTE[dataSize];

	// === 跳转并读取图像数据 ===
	fseek(fp, fileHeader.bfOffBits, SEEK_SET);
	fread(m_pBmpData, 1, dataSize, fp);
	fclose(fp);

	memcpy(m_pBmpOriginalData, m_pBmpData, dataSize);

	m_bUseFread = TRUE;
	Invalidate();


}



void CYY362View::OnFileSave()
{
	if (m_bmpImage.IsNull()) {
		AfxMessageBox(_T("没有可保存的图像"));
		return;
	}

	CFileDialog dlg(FALSE, _T("bmp"), _T("output.bmp"),
		OFN_OVERWRITEPROMPT, _T("BMP Files (*.bmp)|*.bmp||"));
	if (dlg.DoModal() != IDOK)
		return;

	CString strPath = dlg.GetPathName();

	if (FAILED(m_bmpImage.Save(strPath, Gdiplus::ImageFormatBMP))) {
		AfxMessageBox(_T("保存失败"));
	}
	else {
		AfxMessageBox(_T("保存成功"));
	}
}



void CYY362View::OnLButtonDown(UINT nFlags, CPoint point)
{
	if (!m_pBmpData) return;

	int x = point.x;
	int y = m_bmpHeight - 1 - point.y;  // BMP 数据自底向上存储
	if (x < 0 || y < 0 || x >= m_bmpWidth || y >= m_bmpHeight) return;

	int lineBytes = ((m_bmpWidth * m_biBitCount + 31) / 32) * 4;
	BYTE R = 0, G = 0, B = 0;

	if (m_biBitCount == 24) {
		BYTE* pixel = m_pBmpData + y * lineBytes + x * 3;
		B = pixel[0];
		G = pixel[1];
		R = pixel[2];
	}
	else if (m_biBitCount <= 8 && m_pPalette) {
		// 索引色
		int bitsPerPixel = m_biBitCount;
		int index;
		BYTE* line = m_pBmpData + y * lineBytes;

		if (bitsPerPixel == 8)
			index = line[x];
		else if (bitsPerPixel == 4)
			index = (x % 2 == 0) ? (line[x / 2] >> 4) : (line[x / 2] & 0x0F);
		else if (bitsPerPixel == 1)
			index = (line[x / 8] >> (7 - (x % 8))) & 0x01;
		else
			return;

		RGBQUAD color = m_pPalette[index];
		R = color.rgbRed;
		G = color.rgbGreen;
		B = color.rgbBlue;
	}

	CString msg;
	msg.Format(_T("像素坐标: (%d, %d)\nR=%d, G=%d, B=%d"), x, y, R, G, B);
	AfxMessageBox(msg);
}
