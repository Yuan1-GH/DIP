// YY362View.cpp: CYY362View 类的实现
//

#include "pch.h"
#include "MainFrm.h"

#include "framework.h"
// SHARED_HANDLERS 可以在实现预览、缩略图和搜索筛选器句柄的
// ATL 项目中进行定义，并允许与该项目共享文档代码。
#ifndef SHARED_HANDLERS
#include "YY362.h"
#endif

#include "YY362Doc.h"
#include "YY362View.h"
#include "CHistogramDlg.h"


#include <vector>
#include <algorithm>  // 若使用 max_element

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
	ON_COMMAND(ID_Ln, & CYY362View::OnLinearInvert)
	ON_COMMAND(ID_Lc, &CYY362View::OnLinearContrast)
	ON_COMMAND(ID_Hz, &CYY362View::OnHistEqualization)

	ON_WM_MOUSEMOVE()
	ON_WM_CONTEXTMENU()
	ON_COMMAND(ID_32772, &CYY362View::OnImageToGrey)
	ON_COMMAND(ID_GRAY, &CYY362View::OnImageToGrey)
	ON_COMMAND(ID_GRAYGRAPH, &CYY362View::OnHistogram)
	ON_COMMAND(ID_FILE_OPEN, &CYY362View::OnFileOpenFread)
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
	CSize sizeTotal;
	sizeTotal.cx = 1000; // 默认宽度，可自行设定
	sizeTotal.cy = 800;  // 默认高度
	SetScrollSizes(MM_TEXT, sizeTotal);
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

//转成灰度
void CYY362View::OnImageToGrey() // 24位真彩
{
	if (!m_bUseFread || !m_pBmpData) return;
	if (m_bUseFread) {
	int lineBytes = ((m_bmpWidth * m_biBitCount + 31) / 32) * 4;
	if (m_biBitCount == 24) {
		for (int y = 0; y < m_bmpHeight; ++y) {
			BYTE* pLine = m_pBmpData + y * lineBytes;
			for (int x = 0; x < m_bmpWidth; ++x) {
				BYTE* pPixel = pLine + x * 3;
				BYTE gray = static_cast<BYTE>(0.299 * pPixel[2] + 0.587 * pPixel[1] + 0.114 * pPixel[0]);
				pPixel[0] = pPixel[1] = pPixel[2] = gray;
			}
		}
	}
	else if (m_biBitCount == 8) {
		for (int y = 0; y < m_bmpHeight; ++y) {
			BYTE* pLine = m_pBmpData + y * lineBytes;
			for (int x = 0; x < m_bmpWidth; ++x) {
				BYTE index = pLine[x];
				RGBQUAD color = m_pPalette[index];
				BYTE gray = static_cast<BYTE>((color.rgbRed + color.rgbGreen + color.rgbBlue) / 3);
				pLine[x] = gray;  // 写入灰度值索引
			}
		}

		for (int i = 0; i < 256; ++i)
			m_pPalette[i] = RGBQUAD{ static_cast<BYTE>(i), static_cast<BYTE>(i), static_cast<BYTE>(i), 0 };
	}
	else if (m_biBitCount == 4) {
			for (int y = 0; y < m_bmpHeight; ++y) {
			BYTE* pLine = m_pBmpData + y * lineBytes;
			for (int x = 0; x < m_bmpWidth; ++x) {
				// 每字节2像素，高4位和低4位
				BYTE byte = pLine[x / 2];
				BYTE index = (x % 2 == 0) ? (byte >> 4) : (byte & 0x0F);
				RGBQUAD color = m_pPalette[index];
				BYTE gray = static_cast<BYTE>((color.rgbRed + color.rgbGreen + color.rgbBlue) / 3);
				BYTE newIndex = static_cast<BYTE>(gray * 15 / 255); // 映射回0–15
				if (x % 2 == 0)
					pLine[x / 2] = (newIndex << 4) | (pLine[x / 2] & 0x0F);
				else
					pLine[x / 2] = (pLine[x / 2] & 0xF0) | newIndex;
			}
		}
		for (int i = 0; i < 16; ++i) {
			BYTE gray = static_cast<BYTE>(i * 255 / 15);
			m_pPalette[i] = RGBQUAD{
				static_cast<BYTE>(gray),
				static_cast<BYTE>(gray),
				static_cast<BYTE>(gray),
				static_cast<BYTE>(0)
			};
		}
	}
	else if (m_biBitCount == 1 && m_pPalette) {
		m_pPalette[0].rgbBlue = m_pPalette[0].rgbGreen = m_pPalette[0].rgbRed = 0;
		m_pPalette[1].rgbBlue = m_pPalette[1].rgbGreen = m_pPalette[1].rgbRed = 255;
	}

	Invalidate();
}
	
}
//打开BMP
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

//存储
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


//获取指定像素的RGB值
bool CYY362View::GetPixelRGB(int x, int y, BYTE& R, BYTE& G, BYTE& B)
{
	if (!m_pBmpData) return false;
	if (x < 0 || y < 0 || x >= m_bmpWidth || y >= m_bmpHeight) return false;

	int lineBytes = ((m_bmpWidth * m_biBitCount + 31) / 32) * 4;
	R = G = B = 0;

	if (m_biBitCount == 24) {
		BYTE* pixel = m_pBmpData + (m_bmpHeight - 1 - y) * lineBytes + x * 3;
		B = pixel[0];
		G = pixel[1];
		R = pixel[2];
	}
	else if (m_biBitCount <= 8 && m_pPalette) {
		int bitsPerPixel = m_biBitCount;
		int index;
		BYTE* line = m_pBmpData + (m_bmpHeight - 1 - y) * lineBytes;

		if (bitsPerPixel == 8)
			index = line[x];
		else if (bitsPerPixel == 4)
			index = (x % 2 == 0) ? (line[x / 2] >> 4) : (line[x / 2] & 0x0F);
		else if (bitsPerPixel == 1)
			index = (line[x / 8] >> (7 - (x % 8))) & 0x01;
		else
			return false;

		RGBQUAD color = m_pPalette[index];
		R = color.rgbRed;
		G = color.rgbGreen;
		B = color.rgbBlue;
	}
	else return false;

	return true;
}
//鼠标移动显示像素	
void CYY362View::OnMouseMove(UINT nFlags, CPoint point)
{
	BYTE R, G, B;
	int x = point.x;
	int y = point.y;

	CMainFrame* pFrame = (CMainFrame*)AfxGetMainWnd();
	if (!pFrame || !pFrame->GetStatusBarCtrlPtr()) return;

	if (!GetPixelRGB(x, y, R, G, B)) {
		pFrame->GetStatusBarCtrlPtr()->SetPaneText(0, _T("就绪"));
		return;
	}

	CString msg;
	msg.Format(_T("坐标: (%d, %d)   R=%d, G=%d, B=%d"), x, y, R, G, B);
	pFrame->GetStatusBarCtrlPtr()->SetPaneText(0, msg);

	CView::OnMouseMove(nFlags, point);
}

//统计直方图
void CYY362View::ComputeHistogram(
	std::vector<int>& histR,
	std::vector<int>& histG,
	std::vector<int>& histB,
	bool& isGray)
{
	histR.assign(256, 0);
	histG.assign(256, 0);
	histB.assign(256, 0);
	isGray = false;

	if (!m_pBmpData) return;

	int lineBytes = ((m_bmpWidth * m_biBitCount + 31) / 32) * 4;


	if (m_biBitCount == 24) {
		isGray = false;

		for (int y = 0; y < m_bmpHeight; ++y) {
			BYTE* row = m_pBmpData + (m_bmpHeight - 1 - y) * lineBytes;
			for (int x = 0; x < m_bmpWidth; ++x) {
				BYTE B = row[x * 3 + 0];
				BYTE G = row[x * 3 + 1];
				BYTE R = row[x * 3 + 2];

				histR[R]++;
				histG[G]++;
				histB[B]++;
			}
		}
	}

	else if (m_biBitCount <= 8 && m_pPalette)  // 8/4/1 位图像
	{
		isGray = false;  // 注意：调色板图像仍可能是彩色
		int bitsPerPixel = m_biBitCount;
		int lineBytes = ((m_bmpWidth * bitsPerPixel + 31) / 32) * 4;

		for (int y = 0; y < m_bmpHeight; ++y)
		{
			BYTE* row = m_pBmpData + (m_bmpHeight - 1 - y) * lineBytes;

			for (int x = 0; x < m_bmpWidth; ++x)
			{
				int index = 0;
				if (bitsPerPixel == 8)
					index = row[x];
				else if (bitsPerPixel == 4)
					index = (x % 2 == 0) ? (row[x / 2] >> 4) : (row[x / 2] & 0x0F);
				else if (bitsPerPixel == 1)
					index = (row[x / 8] >> (7 - (x % 8))) & 0x01;

				RGBQUAD c = m_pPalette[index];
				histR[c.rgbRed]++;
				histG[c.rgbGreen]++;
				histB[c.rgbBlue]++;
			}
		}
	}

}




void CYY362View::OnHistogram()
{
	std::vector<int> histR, histG, histB;
	bool isGray;
	ComputeHistogram(histR, histG, histB, isGray);

	CHistogramDlg dlg(histR, histG, histB, isGray);
	dlg.DoModal();
}


//线性点运算—反色
void CYY362View::OnLinearInvert()
{
	if (!m_bUseFread || !m_pBmpData) {
		AfxMessageBox(_T("请先打开图像！"));
		return;
	}

	if (m_biBitCount == 24)
	{
		int lineBytes = ((m_bmpWidth * 24 + 31) / 32) * 4;
		for (int y = 0; y < m_bmpHeight; ++y) {
			BYTE* pLine = m_pBmpData + y * lineBytes;
			for (int x = 0; x < m_bmpWidth * 3; ++x) {
				pLine[x] = 255 - pLine[x];
			}
		}
	}
	else if (m_biBitCount <= 8 && m_pPalette)
	{
		int colorCount = 1 << m_biBitCount;
		for (int i = 0; i < colorCount; ++i) {
			m_pPalette[i].rgbRed = 255 - m_pPalette[i].rgbRed;
			m_pPalette[i].rgbGreen = 255 - m_pPalette[i].rgbGreen;
			m_pPalette[i].rgbBlue = 255 - m_pPalette[i].rgbBlue;
		}
	}

	Invalidate(); 
}

//线性点运算—增加对比度
void CYY362View::OnLinearContrast()
{
	// k > 1.0 增强对比度
	// k < 1.0 降低对比度
	// k = 1.0 原图
	double k = 1.1;

	if (!m_bUseFread || !m_pBmpData) {
		AfxMessageBox(_T("请先打开图像！"));
		return;
	}

	auto CalcContrast = [k](BYTE val) -> BYTE {
		int newVal = static_cast<int>(k * (val - 127) + 127);
		if (newVal > 255) return 255;
		if (newVal < 0) return 0;
		return static_cast<BYTE>(newVal);
		};

	if (m_biBitCount == 24)
	{
		int lineBytes = ((m_bmpWidth * 24 + 31) / 32) * 4;
		for (int y = 0; y < m_bmpHeight; ++y) {
			BYTE* pLine = m_pBmpData + y * lineBytes;
			for (int x = 0; x < m_bmpWidth * 3; ++x) {
				pLine[x] = CalcContrast(pLine[x]);
			}
		}
	}
	else if (m_biBitCount <= 8 && m_pPalette)
	{
		int colorCount = 1 << m_biBitCount;
		for (int i = 0; i < colorCount; ++i) {
			m_pPalette[i].rgbRed = CalcContrast(m_pPalette[i].rgbRed);
			m_pPalette[i].rgbGreen = CalcContrast(m_pPalette[i].rgbGreen);
			m_pPalette[i].rgbBlue = CalcContrast(m_pPalette[i].rgbBlue);
		}
	}

	Invalidate();
}

//直方图均衡化
void CYY362View::OnHistEqualization()
{
	if (!m_bUseFread || !m_pBmpData) {
		AfxMessageBox(_T("请先打开图像！"));
		return;
	}

	int totalPixels = m_bmpWidth * m_bmpHeight;
	if (totalPixels == 0) return;


	if (m_biBitCount == 24)
	{

		long histR[256] = { 0 }, histG[256] = { 0 }, histB[256] = { 0 };
		int lineBytes = ((m_bmpWidth * 24 + 31) / 32) * 4;

		for (int y = 0; y < m_bmpHeight; ++y) {
			BYTE* pLine = m_pBmpData + y * lineBytes;
			for (int x = 0; x < m_bmpWidth; ++x) {
				histB[pLine[x * 3 + 0]]++;
				histG[pLine[x * 3 + 1]]++;
				histR[pLine[x * 3 + 2]]++;
			}
		}


		BYTE lutR[256], lutG[256], lutB[256];
		double sumR = 0, sumG = 0, sumB = 0;
		double scale = 255.0 / totalPixels;

		for (int i = 0; i < 256; ++i) {
			sumR += histR[i];
			sumG += histG[i];
			sumB += histB[i];

			lutR[i] = static_cast<BYTE>(sumR * scale + 0.5);
			lutG[i] = static_cast<BYTE>(sumG * scale + 0.5);
			lutB[i] = static_cast<BYTE>(sumB * scale + 0.5);
		}


		for (int y = 0; y < m_bmpHeight; ++y) {
			BYTE* pLine = m_pBmpData + y * lineBytes;
			for (int x = 0; x < m_bmpWidth; ++x) {
				pLine[x * 3 + 0] = lutB[pLine[x * 3 + 0]];
				pLine[x * 3 + 1] = lutG[pLine[x * 3 + 1]];
				pLine[x * 3 + 2] = lutR[pLine[x * 3 + 2]];
			}
		}
	}

	else if (m_biBitCount == 8 && m_pPalette)
	{

		long hist[256] = { 0 };
		int lineBytes = ((m_bmpWidth * 8 + 31) / 32) * 4;

		for (int y = 0; y < m_bmpHeight; ++y) {
			BYTE* pLine = m_pBmpData + y * lineBytes;
			for (int x = 0; x < m_bmpWidth; ++x) {
				BYTE index = pLine[x];
				RGBQUAD c = m_pPalette[index];
				int Y = (int)(0.299 * c.rgbRed + 0.587 * c.rgbGreen + 0.114 * c.rgbBlue);
				if (Y < 0) Y = 0; if (Y > 255) Y = 255;
				hist[Y]++;
			}
		}


		BYTE lutY[256];
		double sum = 0;
		double scale = 255.0 / totalPixels;

		for (int i = 0; i < 256; ++i) {
			sum += hist[i];
			lutY[i] = static_cast<BYTE>(sum * scale + 0.5);
		}


		for (int i = 0; i < 256; ++i) {
			RGBQUAD& c = m_pPalette[i];

			double oldY = 0.299 * c.rgbRed + 0.587 * c.rgbGreen + 0.114 * c.rgbBlue;
			if (oldY < 1.0) oldY = 1.0; 

			double newY = lutY[(int)oldY];


			double ratio = newY / oldY;


			double r = c.rgbRed * ratio;
			double g = c.rgbGreen * ratio;
			double b = c.rgbBlue * ratio;


			if (r > 255) r = 255;
			if (g > 255) g = 255;
			if (b > 255) b = 255;

			c.rgbRed = (BYTE)r;
			c.rgbGreen = (BYTE)g;
			c.rgbBlue = (BYTE)b;
		}
	}
	Invalidate();
}