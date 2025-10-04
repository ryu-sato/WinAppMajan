//======================================================================
//
//	MAJAN (ver 1.0)
//
//		majan.c
//
//	履歴
//		ver 1.0		初バージョン
//
//					Copyright all right reserved Sand (2002)
//
//======================================================================

#include <windows.h>
#include <time.h>
#include "resource.h"
#include "general.h"

#define  IDS_APPNAME		"Majan"
#define  IDS_APPTITLE		"麻雀"
#define  IDS_GAMECLEAR		"クリアー!!!\nもう一度やりますか？"

#define  MAX_MOVE_COUNT		3

#define  PAI_NUMX			17
#define  PAI_NUMY			8

#define  PS_HELP			1
#define  PS_CANDELETE		2
#define  PS_SELECTED		3
#define  PS_MOVABLE			4

extern void             CreateComboGauge (HWND, HINSTANCE) ;

       int     WINAPI   WinMain         (HINSTANCE, HINSTANCE, LPSTR, int) ;
static LRESULT CALLBACK MainWndProc     (HWND, UINT, WPARAM, LPARAM) ;
static void             DrawPai         (HDC, HINSTANCE, int, int, int) ;
static void             SetPaiAtRandom  (void) ;
static void             PaiRect         (HDC, RECT *, HPEN) ;
static void             ResetStyles     (void) ;
static void             SetMovablePos   (int, int) ;
static void             CheckMovablePos (int, int, int, int, int) ;
static void             DeletePai       (int, int, int, int) ;
static void             SelectPai       (int, int) ;
static void             SetUndo         (int, int, int, int, int) ;
static void             Undo            (void) ;
static void             DispPolyDigit   (HDC, int) ;
static void             DispGameClear   (HWND hWnd) ;

static void             DrawPointDigit  (HDC, HINSTANCE, int, int, int) ;

typedef struct
{
	int  iIndex ;
	UINT uStyle ;
}
PAIDATA ;

typedef struct
{
	int x1, y1 ;
	int x2, y2 ;
	int index ;
}
UNDO ;

static UNDO    undo ;
static HBRUSH  hBoardBrush ;
static PAIDATA PaiData[19][10] ;

int WINAPI WinMain (HINSTANCE hInstance, HINSTANCE hPrevInst,
					LPSTR lpCmdLine, int nCmdShow)
{
	WNDCLASS   wc ;
	HWND       hWnd ;
	MSG        msg ;

	hBoardBrush = CreateSolidBrush (COLOR_BOARD) ;

	wc.style		 = CS_HREDRAW | CS_VREDRAW ;
	wc.lpfnWndProc	 = MainWndProc ;
	wc.cbClsExtra	 = 0 ;
	wc.cbWndExtra	 = 0 ;
	wc.hInstance	 = hInstance ;
	wc.hIcon		 = LoadIcon (NULL, IDI_APPLICATION) ;
	wc.hCursor		 = LoadCursor (NULL, IDC_ARROW) ;
	wc.hbrBackground = hBoardBrush ;
	wc.lpszMenuName	 = IDS_APPNAME ;
	wc.lpszClassName = IDS_APPNAME ;

	if (!RegisterClass (&wc))
		return 0 ;

	hWnd = CreateWindow (IDS_APPNAME, IDS_APPTITLE,
						 WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU,
						 CW_USEDEFAULT, CW_USEDEFAULT,
						 PAI_WIDTH  * 20 + GetSystemMetrics(SM_CXEDGE) * 2
										 + GetSystemMetrics(SM_CXBORDER) * 2,
						 PAI_HEIGHT * 10 + GetSystemMetrics(SM_CYMENU)
										 + GetSystemMetrics(SM_CYEDGE) * 2
										 + GetSystemMetrics(SM_CYBORDER) * 2
										 + GetSystemMetrics(SM_CYCAPTION),
						 NULL, NULL, hInstance, NULL) ;

	ShowWindow (hWnd, nCmdShow) ;
	UpdateWindow (hWnd) ;

	while (GetMessage (&msg, NULL, 0, 0))
	{
		TranslateMessage (&msg) ;
		DispatchMessage (&msg) ;
	}

	DeleteObject (hBoardBrush) ;
	return msg.wParam ;
}

LRESULT CALLBACK MainWndProc (HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
	static HINSTANCE   hInst ;
	static int         iPaiCount, iMode, xSelect, ySelect ;
	       HDC         hdc ;
	       PAINTSTRUCT ps ;
		   COLORREF    color ;
		   RECT        rect ;
		   HMENU       hMenu ;
		   UINT        uState ;
	       int         x, y, yEnd, xEnd, xClick, yClick ;

	switch (msg)
	{
	case WM_CREATE:
		hInst = ((LPCREATESTRUCT) lParam)->hInstance ;
		CreateComboGauge (hWnd, hInst) ;
		SendMessage (hWnd, WM_COMMAND, IDM_RESET, 0) ;
		return 0 ;

	case WM_RBUTTONDOWN:
		ResetStyles () ;
		InvalidateRect (hWnd, NULL, FALSE) ;
		return 0 ;

	case WM_LBUTTONDOWN:
		xClick = LOWORD (lParam) / PAI_WIDTH ;
		yClick = HIWORD (lParam) / PAI_HEIGHT ;

			/* 牌が無いところをクリックした場合 */

		if (PaiData[xClick][yClick].iIndex == 0)
			return 0 ;

		if (PaiData[xClick][yClick].uStyle == PS_CANDELETE)
		{
			DeletePai (xSelect, ySelect, xClick, yClick) ;
			iPaiCount -= 2 ;
			ResetStyles () ;

				/* ゲームクリアー */
			if (iPaiCount == 0)
			{
				InvalidateRect (hWnd, NULL, FALSE) ;
				DispGameClear (hWnd) ;
				return 0 ;
			}
		}
		else
		{
			xSelect = xClick ;
			ySelect = yClick ;

			ResetStyles () ;
			SelectPai (xSelect, ySelect) ;
		}
		InvalidateRect (hWnd, NULL, FALSE) ;
		return 0 ;

	case WM_PAINT:
		hdc = BeginPaint (hWnd, &ps) ;

		yEnd = ps.rcPaint.bottom / PAI_HEIGHT ;
		xEnd = ps.rcPaint.right  / PAI_WIDTH ;

		for (y = ps.rcPaint.top / PAI_HEIGHT ; y <= yEnd ; y++)
		{
			for (x = ps.rcPaint.left / PAI_WIDTH ; x <= xEnd ; x++)
			{
				SetRect (&rect, PAI_WIDTH * x,       PAI_HEIGHT * y,
								PAI_WIDTH * (x + 1), PAI_HEIGHT * (y + 1)) ;

					/* 何のデータも無い時 */

				if (PaiData[x][y].iIndex == 0 && PaiData[x][y].uStyle == 0)
				{
					FillRect (hdc, &rect, hBoardBrush) ;
					continue ;
				}

				DrawPai (hdc, hInst, rect.left, rect.top, PaiData[x][y].iIndex) ;

					/* 牌の状態を描画 */

				switch (PaiData[x][y].uStyle)
				{
				case PS_HELP:
				case PS_CANDELETE:
					if (iMode > 0)
						break ;

						/* 初級のみで表示 */

					color = PaiData[x][y].uStyle == PS_HELP ?
									COLOR_HELP : COLOR_CANDELETE;
					PaiRect (hdc, &rect, CreatePen (PS_INSIDEFRAME, 3, color)) ;
					break ;

				case PS_SELECTED:

						/* 常に表示 */

					PatBlt (hdc, rect.left, rect.top,
							PAI_WIDTH, PAI_HEIGHT, DSTINVERT) ;
					break ;

				case PS_MOVABLE:
					if (iMode > 1)
						break ;

						/* 初級・中級で表示 */

					PaiRect (hdc, &rect, CreatePen (PS_DOT, 1, RGB (0, 0, 0))) ;
					break ;
				}
			}
		}

		EndPaint (hWnd, &ps) ;
		return 0 ;

	case WM_INITMENUPOPUP:
		hMenu = (HMENU) wParam ;
		switch (LOWORD (lParam))
		{
		case 0:
			uState = (undo.index == 0) ? MF_GRAYED : MF_ENABLED ;
			EnableMenuItem (hMenu, IDM_UNDO, uState) ;

		case 1:
			CheckMenuItem (hMenu, IDM_MODE_EASY,
								(iMode == 0) ? MF_CHECKED : MF_UNCHECKED) ;
			CheckMenuItem (hMenu, IDM_MODE_NORMAL,
								(iMode == 1) ? MF_CHECKED : MF_UNCHECKED) ;
			CheckMenuItem (hMenu, IDM_MODE_HARD,
								(iMode == 2) ? MF_CHECKED : MF_UNCHECKED) ;
		}
		return 0 ;

	case WM_COMMAND:
		switch (LOWORD (wParam))
		{
		case IDM_RESET:
			srand (time (NULL)) ;
			SetPaiAtRandom () ;
			iPaiCount = PAI_SUM * 4 ;
			ZeroMemory (&undo, sizeof (UNDO)) ;
			InvalidateRect (hWnd, NULL, FALSE) ;
			return 0 ;

		case IDM_UNDO:
			Undo () ;
			ResetStyles () ;
			InvalidateRect (hWnd, NULL, FALSE) ;
			return 0 ;

		case IDM_MODE_EASY:
		case IDM_MODE_NORMAL:
		case IDM_MODE_HARD:
			iMode = LOWORD (wParam) - IDM_MODE_EASY ;
			return 0 ;

		case IDM_APPEXIT:
			SendMessage (hWnd, WM_CLOSE, 0, 0) ;
			return 0 ;
		}
		return 0 ;

	case WM_CLOSE:
		DestroyWindow (hWnd) ;
		return 0 ;

	case WM_DESTROY:
		PostQuitMessage (0) ;
		return 0 ;
	}
	return DefWindowProc(hWnd, msg, wParam, lParam) ;
}

void SetPaiAtRandom (void)
{
	int x, y, i, j ;

	ZeroMemory (&PaiData, sizeof (PaiData)) ;
	for (i = 0 ; i < PAI_SUM ; i++)
	{
		for (j = 0 ; j < 4 ; j++) /* 一種類当たりの牌の数 */
		{
			do
			{
				x = 1 + rand () % PAI_NUMX ;
				y = 1 + rand () % PAI_NUMY ;
			}
			while (PaiData[x][y].iIndex != 0) ;

			PaiData[x][y].iIndex = IDB_CHUN + i ;
		}
	}
}

void DrawPai (HDC hdc, HINSTANCE hInstance, int x, int y, int iIndex)
{
	HDC     hdcMem ;
	HBITMAP hBitmap ;

	if (iIndex < IDB_CHUN || iIndex > IDB_CHUN + PAI_SUM)
		return ;

	hBitmap = LoadBitmap (hInstance, MAKEINTRESOURCE (iIndex)) ;
	hdcMem = CreateCompatibleDC (hdc) ;

	SelectObject (hdcMem, hBitmap) ;
	BitBlt (hdc, x, y, PAI_WIDTH, PAI_HEIGHT, hdcMem, 0, 0, SRCCOPY) ;

	DeleteDC (hdcMem) ;
	DeleteObject (hBitmap) ;
}

void PaiRect (HDC hdc, RECT *rect, HPEN hPen)
{
	HPEN   hPenOld ;
	HBRUSH hBrushOld ;

	hPenOld   = SelectObject (hdc, hPen) ;
	hBrushOld = SelectObject (hdc, GetStockObject (NULL_BRUSH)) ;

	Rectangle (hdc, rect->left, rect->top, rect->right, rect->bottom) ;

	DeleteObject (SelectObject (hdc, hPenOld)) ;
	SelectObject (hdc, hBrushOld) ;
}

void ResetStyles (void)
{
	int x, y ;

	for (y = 0 ; y < 10 ; y++)
		for (x = 0 ; x < 19 ; x++)
			PaiData[x][y].uStyle = 0 ;
}

void SetMovablePos (int xOrg, int yOrg)
{
	CheckMovablePos (MAX_MOVE_COUNT, xOrg, yOrg, +1,  0) ;
	CheckMovablePos (MAX_MOVE_COUNT, xOrg, yOrg, -1,  0) ;
	CheckMovablePos (MAX_MOVE_COUNT, xOrg, yOrg,  0, +1) ;
	CheckMovablePos (MAX_MOVE_COUNT, xOrg, yOrg,  0, -1) ;
}

void CheckMovablePos (int iMaxCount, int xOrg, int yOrg, int xDelta, int yDelta)
{
	int x, y ;

	for (x = xOrg + xDelta, y = yOrg + yDelta ;
		 x >= 0 && x < 19 && y >= 0 && y < 10 ;
		 x += xDelta, y += yDelta)
	{
		if (PaiData[x][y].iIndex != 0)
			break ;

		PaiData[x][y].uStyle = PS_MOVABLE ;
		if (iMaxCount > 1)
		{
			CheckMovablePos (iMaxCount - 1, x, y, yDelta,      xDelta) ;
			CheckMovablePos (iMaxCount - 1, x, y, yDelta * -1, xDelta * -1) ;
		}
	}
}

void DeletePai (int x1, int y1, int x2, int y2)
{
	SetUndo (x1, y1, x2, y2, PaiData[x1][y1].iIndex) ;

	ZeroMemory (&PaiData[x1][y1], sizeof (PAIDATA)) ;
	ZeroMemory (&PaiData[x2][y2], sizeof (PAIDATA)) ;
}

void SelectPai (int xSelect, int ySelect)
{
	int x, y, index = PaiData[xSelect][ySelect].iIndex ;

	SetMovablePos (xSelect, ySelect) ;
	for (y = 0 ; y < 10 ; y++)
	{
		for (x = 0 ; x < 19 ; x++)
		{
			if (PaiData[x][y].iIndex != index)
				continue ;

			if (x == xSelect && y == ySelect)
				PaiData[x][y].uStyle = PS_SELECTED ;

						/* 移動した後消せる場合 */
			else if (PaiData[x + 1][y].uStyle == PS_MOVABLE ||
					 PaiData[x - 1][y].uStyle == PS_MOVABLE ||
					 PaiData[x][y + 1].uStyle == PS_MOVABLE ||
					 PaiData[x][y - 1].uStyle == PS_MOVABLE ||
						/* 選択した牌と同じ牌が隣り合っていた場合 */
					 ((x == xSelect + 1 || x == xSelect - 1) && y == ySelect) ||
					 ((y == ySelect + 1 || y == ySelect - 1) && x == xSelect))
				PaiData[x][y].uStyle = PS_CANDELETE ;

			else
				PaiData[x][y].uStyle = PS_HELP ;
		}
	}
}

void SetUndo (int x1, int y1, int x2, int y2, int index)
{
	undo.x1 = x1 ;
	undo.y1 = y1 ;
	undo.x2 = x2 ;
	undo.y2 = y2 ;
	undo.index = index ;
}

void Undo (void)
{
	if (PaiData[undo.x1][undo.y1].iIndex || PaiData[undo.x2][undo.y2].iIndex)
		return ;

	PaiData[undo.x1][undo.y1].iIndex = undo.index ;
	PaiData[undo.x2][undo.y2].iIndex = undo.index ;
	ZeroMemory (&undo, sizeof (UNDO)) ;
}

void DispGameClear (HWND hWnd)
{
	if (MessageBox (hWnd, IDS_GAMECLEAR, IDS_APPTITLE, MB_YESNO) == IDYES)
		SendMessage(hWnd, WM_COMMAND, IDM_RESET, 0);
	else
		SendMessage(hWnd, WM_COMMAND, IDM_APPEXIT, 0);
}

void DispPolyDigit (HDC hdc, int iNumber)
{
	static BOOL  bDraw[10][7] = {
					1, 1, 1, 0, 1, 1, 1,	// 0
					0, 0, 1, 0, 0, 1, 0,	// 1
					1, 0, 1, 1, 1, 0, 1,	// 2
					1, 0, 1, 1, 0, 1, 1,	// 3
					0, 1, 1, 1, 0, 1, 0,	// 4
					1, 1, 0, 1, 0, 1, 1,	// 5
					1, 1, 0, 1, 1, 1, 1,	// 6
					1, 0, 1, 0, 0, 1, 0,	// 7
					1, 1, 1, 1, 1, 1, 1,	// 8
					1, 1, 1, 1, 1, 0, 1,} ;	// 9
	static POINT ptDraw[7][6] = {
					 7,  6,  11,  2,  31,  2,  35,  6,  31, 10,  11, 10,
					 6,  7,  10, 11,  10, 31,   6, 35,   2, 31,   2, 11,
					36,  7,  40, 11,  40, 31,  36, 35,  32, 31,  32, 11,
					 7, 36,  11, 32,  31, 32,  35, 36,  31, 40,  11, 40,
					 6, 37,  10, 41,  10, 61,   6, 65,   2, 61,   2, 41,
					36, 37,  40, 41,  40, 61,  36, 65,  32, 61,  32, 41,
					 7, 66,  11, 62,  31, 62,  35, 66,  31, 70,  11, 70,} ;
	int          i ;

	if (iNumber >= 10)
		return ;

	for (i = 0 ; i < 7 ; i++)
		if (bDraw[iNumber][i])
			Polygon (hdc, ptDraw[i], 6) ;
}

void DrawPointDigit (HDC hdc, HINSTANCE hInstance, int x, int y, int iIndex)
{
	HDC     hdcMem ;
	HBITMAP hBitmap ;

	if (iIndex < IDB_POINT_0 || iIndex > IDB_POINT_9)
		return ;

	hBitmap = LoadBitmap (hInstance, MAKEINTRESOURCE (iIndex)) ;
	hdcMem = CreateCompatibleDC (hdc) ;

	SelectObject (hdcMem, hBitmap) ;
	BitBlt (hdc, x, y, 11, 16, hdcMem, 0, 0, SRCAND) ;

	DeleteDC (hdcMem) ;
	DeleteObject (hBitmap) ;
}

