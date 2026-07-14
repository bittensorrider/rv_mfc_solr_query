
// MFC_test_CurlDlg.h : header file
//

#pragma once


// CMFCtestCurlDlg dialog
class CMFCtestCurlDlg : public CDialogEx
{
// Construction
public:
	CMFCtestCurlDlg(CWnd* pParent = nullptr);	// standard constructor

// Dialog Data
 #ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_MFC_TEST_CURL_DIALOG	};
 #endif
	

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);	// DDX/DDV support

	virtual void OnOK() {}
	// virtual void OnCancel() {}
// Implementation
protected:

	// Generated message map functions
	virtual BOOL OnInitDialog();
	DECLARE_MESSAGE_MAP()

private:
	void print_query_result(std::string& rawData, BOOL bDirectPrint);

	void do_reposition_ctrls();

public:
	afx_msg void OnBnClickedOk();
	afx_msg void OnBnClickedBtnFlask1();
	afx_msg void OnBnClickedBtnFlask2();
	
};

//.EOF

