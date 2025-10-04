//======================================================================
//
//	MAJAN (ver 1.0)
//
//		combo_gauge.c
//
//					Copyright all right reserved Sand (2002)
//
//======================================================================

#include <windows.h>
#include "general.h"

void CreateComboGauge (HWND, HINSTANCE) ;

LRESULT CALLBACK ComboGaugeProc (HWND hWnd, UINT uMsg,
								 WPARAM wParam, LPARAM lParam)
{
	switch (uMsg)
	{
	case WM_CTLCOLORSTATIC:
		return (LRESULT)(HBRUSH) GetStockObject (WHITE_BRUSH) ;
	}
}

void CreateComboGauge (HWND hWndParent, HINSTANCE hInstance)
{
	CreateWindow ("Static", NULL, WS_VISIBLE | WS_CHILD | WS_BORDER,
				  PAI_WIDTH  * 19, 0, PAI_WIDTH, PAI_HEIGHT * 10,
				  hWndParent, (HMENU) 1, hInstance, &ComboGaugeProc) ;
}
