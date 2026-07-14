#include "pch.h"
#include "BuildQueryString.h"
#include "MFC_test_Curl.h"
#include "MFC_test_CurlDlg.h"



//.*=======================================================
//.func: const and dest...
//.desc:
//.
CBuildQueryString::CBuildQueryString()
{

}

CBuildQueryString::~CBuildQueryString()
{

}


//.*=======================================================
//.func: do_building
//.desc:
//.
std::string CBuildQueryString::do_building(CMFCtestCurlDlg* pMainWnd)
{
	CString strTmp;
	std::string raw_json;

	Json::Value root;
	// Create an empty array
	Json::Value emptyArray(Json::arrayValue);

	//. first, make root node.
	
	root["user_id"] = "xxx";
	root["password"] = "xxxxx";
	root["type"] = "q";
	root["m_f"] = "";
	root["op"] = "";
	root["rows"] = 10;
	root["start"] = 0;
	root["txt_include"] = emptyArray;
	root["txt_exclude"] = emptyArray;
	root["duration_limit"] = emptyArray;

	//. set op type, start, rows integer.
	CComboBox* pComb = (CComboBox*)pMainWnd->GetDlgItem(IDC_COMBO_OP);
	pComb->GetWindowText(strTmp);
	root["op"] = std::string(CT2CA(strTmp));

	CWnd* pEdit = pMainWnd->GetDlgItem(IDC_EDIT_START);
	pEdit->GetWindowText(strTmp);
	root["start"] = _ttoi((LPCTSTR)strTmp);

	pEdit = pMainWnd->GetDlgItem(IDC_EDIT_ROWS);
	pEdit->GetWindowText(strTmp);
	root["rows"] = _ttoi((LPCTSTR)strTmp);

	//. second, parse include words.
	CEdit* pIncludeEdit = (CEdit*)pMainWnd->GetDlgItem(IDC_EDIT_INCLUDE_WORDS);
	int nLineCnt = pIncludeEdit->GetLineCount();
	
	for (int i = 0; i < nLineCnt; ++i) {
		// Get the length of the line (including the terminating null character)
		int lineLength = pIncludeEdit->LineLength(pIncludeEdit->LineIndex(i));
		if (lineLength <= 0)
			continue;

		CString lineText;
		// Ensure the buffer is large enough to hold the line
		pIncludeEdit->GetLine(i, lineText.GetBuffer(lineLength), lineLength + 1);
		lineText.ReleaseBuffer(lineLength);

		std::string& strLine = std::string(CT2CA(lineText));
		root["txt_include"].append(strLine);
	}

	//. third, parse exclude words.
	CEdit* pExcludeEdit = (CEdit*)pMainWnd->GetDlgItem(IDC_EDIT_EXCLUDE_WORDS);
	nLineCnt = pExcludeEdit->GetLineCount();

	for (int i = 0; i < nLineCnt; ++i) {
		// Get the length of the line (including the terminating null character)
		int lineLength = pExcludeEdit->LineLength(pExcludeEdit->LineIndex(i));
		if (lineLength <= 0)
			continue;

		CString lineText;
		// Ensure the buffer is large enough to hold the line
		pExcludeEdit->GetLine(i, lineText.GetBuffer(lineLength), lineLength + 1);
		lineText.ReleaseBuffer(lineLength);

		std::string& strLine = std::string(CT2CA(lineText));
		root["txt_exclude"].append(strLine);
	}

	//. forth, parse duration interval.
	CEdit* pDurationFromEdit = (CEdit*)pMainWnd->GetDlgItem(IDC_EDIT_DURATION_FROM);
	CEdit* pDurationToEdit = (CEdit*)pMainWnd->GetDlgItem(IDC_EDIT_DURATION_TO);
	pDurationFromEdit->GetWindowText(strTmp);
	float fDurationFrom = (float)_ttof((LPCTSTR)strTmp);
	if (fDurationFrom >= 0) {
		pDurationToEdit->GetWindowText(strTmp);
		float fDurationTo = (float)_ttof((LPCTSTR)strTmp);
		if (fDurationTo > 0 && fDurationTo > fDurationFrom) {
			root["duration_limit"].append(fDurationFrom);
			root["duration_limit"].append(fDurationTo);
		}
	}

	Json::StreamWriterBuilder builder;
	raw_json = Json::writeString(builder, root);

	return raw_json;
}


//.EOF
