#ifndef __WIRTEAVI
#define __WIRTEAVI
#include <vfw.h>

#define TEXT_HEIGHT	20
#define AVIIF_KEYFRAME	0x00000010L // this frame is a key frame.
#define BUFSIZE 260

#define CDibPalette void

#ifdef __WRITEAVI
/////////////////////////////////////////////////////////////////////////////
// Class Name : CDibBitmap
// Maker      : Vampyre
// Date       : 
// Remarks    :
//   Device-independent bitmap class
//
class CDibBitmap : public CBitmap
{
protected:
	BITMAPINFOHEADER m_infoHeader;
	LPBYTE m_pData; // Memory pointer
	int m_nWidth ; // The bitmap size is set to a multiple of 4 depending on the alignment method.
	int m_nHeight; // The bitmap size is set to a multiple of 4 depending on the alignment method.

public:
	CDibBitmap() { m_pData = 0; }
	~CDibBitmap() {	DeleteObject(); }
	void   CreateDIBSection(CDC* pDC, CDibPalette* pPal,int nWidth,int nHeight,WORD nBitCount = 8);
	CSize  GetSize      () { return CSize(m_infoHeader.biWidth,-m_infoHeader.biHeight); }
	LPBYTE GetData      () { return m_pData; }
	int    GetWidth     () { return m_infoHeader.biWidth      ; } // Real image size rounded to a multiple of 4
	int    GetHeight    () { return abs(m_infoHeader.biHeight); } // Real image size
	int    GetPgWidth   () { return m_nWidth ; } // Size actually entered
	int    GetPgHeight  () { return m_nHeight; } // Size actually entered
	WORD   GetBitCount  () { return m_infoHeader.biBitCount; }
virtual	BOOL Load(LPCSTR lpszFileName) { return TRUE; }
virtual void CreateDib(CDC* pDc,CDibPalette* pPal) { };
};

class CAVIFile : public CObject
{
public:
	CAVIFile(LPCTSTR lpszFileName, int xdim = -1, int ydim = -1);
	virtual ~CAVIFile();

	virtual bool AddFrame(CBitmap& bmp);
	CString GetFName() const             {return FName;};
	virtual bool IsOK() const            {return bOK;};

private:
	CString FName;
	int xDim;
	int yDim;

	AVISTREAMINFO strhdr;
	PAVIFILE pfile;
	PAVISTREAM ps;
	PAVISTREAM psCompressed;
	PAVISTREAM psText;
	AVICOMPRESSOPTIONS opts;
	AVICOMPRESSOPTIONS FAR * aopts[1];
	DWORD dwTextFormat;
	char szText[BUFSIZE];
	int nFrames;
	bool bOK;
};
#endif // __WRITEAVI
#endif