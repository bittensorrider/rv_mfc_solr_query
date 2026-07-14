
// MFC_test_Curl.h : main header file for the PROJECT_NAME application
//

#pragma once

#ifndef __AFXWIN_H__
	#error "include 'pch.h' before including this file for PCH"
#endif

#include "resource.h"		// main symbols


// CMFCtestCurlApp:
// See MFC_test_Curl.cpp for the implementation of this class
//
class CMFCtestCurlDlg;
class CMFCtestCurlApp : public CWinApp
{
public:
	CMFCtestCurlApp();

// Overrides
public:
	virtual BOOL InitInstance();

// Implementation

	DECLARE_MESSAGE_MAP()
};

extern CMFCtestCurlApp theApp;
extern CMFCtestCurlDlg* theMainWnd;
