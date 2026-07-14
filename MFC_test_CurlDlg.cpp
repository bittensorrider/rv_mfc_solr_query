
// MFC_test_CurlDlg.cpp : implementation file
//

#include "pch.h"
#include "framework.h"
#include "MFC_test_Curl.h"
#include "MFC_test_CurlDlg.h"
#include "afxdialogex.h"


#include "SendRequest.h"
#include "BuildQueryString.h"


#ifdef _DEBUG
#define new DEBUG_NEW
#endif



// CMFCtestCurlDlg dialog

CMFCtestCurlDlg::CMFCtestCurlDlg(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_MFC_TEST_CURL_DIALOG, pParent)
{
    theMainWnd = this;
}

void CMFCtestCurlDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
}

BEGIN_MESSAGE_MAP(CMFCtestCurlDlg, CDialogEx)
	ON_BN_CLICKED(IDC_BTN_FLASK1, &CMFCtestCurlDlg::OnBnClickedBtnFlask1)
    ON_BN_CLICKED(IDC_BTN_FLASK2, &CMFCtestCurlDlg::OnBnClickedBtnFlask2)
    ON_BN_CLICKED(IDOK, &CMFCtestCurlDlg::OnBnClickedOk)
END_MESSAGE_MAP()


// CMFCtestCurlDlg message handlers

BOOL CMFCtestCurlDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();

    do_reposition_ctrls();

	return TRUE;  
}

//.*======================================================================
//.func: do_reposition_ctrls
//.desc:
//.
void CMFCtestCurlDlg::do_reposition_ctrls()
{
    CRect rcTmp;
    CRect rcParent;
    CRect rcMem;

    GetClientRect(rcParent);

    /////
    CWnd* pExitBtn = GetDlgItem(IDOK);
    pExitBtn->GetClientRect(rcTmp);

    rcMem.SetRect(rcParent.right - rcTmp.Width() - 10, rcParent.bottom - rcTmp.Height() - 10, 
        rcParent.right - 10, rcParent.bottom - 10);

    pExitBtn->MoveWindow(rcMem, TRUE);

    ////
    CWnd* pResultEdit = GetDlgItem(IDC_EDIT_RESULT);
    pResultEdit->GetClientRect(rcTmp);

    rcMem.SetRect(300, 10, rcParent.right - 10, rcParent.bottom - 50);

    pResultEdit->MoveWindow(rcMem,TRUE);

    ////////////////////////////////////////
    //. some init controls.
    CComboBox* pComb = (CComboBox*)GetDlgItem(IDC_COMBO_OP);
    pComb->AddString(_T("OR"));
    pComb->AddString(_T("AND"));
    pComb->SetCurSel(0);

    GetDlgItem(IDC_EDIT_START)->SetWindowText(_T("0"));
    GetDlgItem(IDC_EDIT_ROWS)->SetWindowText(_T("10"));


}

//.*======================================================================
//.func: OnBnClickedOk
//.desc:
//.
void CMFCtestCurlDlg::OnBnClickedOk()
{
    CDialogEx::OnOK();
}


//.*======================================================================
//.func: print_query_result
//.desc:
//.
void CMFCtestCurlDlg::print_query_result(std::string& rawData, BOOL bDirectPrint)
{
    USES_CONVERSION;

    char* pTmpBuff = NULL;

    CEdit* pEdit = (CEdit*)GetDlgItem(IDC_EDIT_RESULT);

    if (bDirectPrint == TRUE) {
        TCHAR* pContent = A2T(rawData.c_str());

        pEdit->SetWindowTextW(pContent);
    }
    else {

        std::string strResult;
        std::string strTmp;
        
        const auto rawJsonLength = static_cast<int>(rawData.length());
        JSONCPP_STRING err;
        Json::Value root;

        Json::CharReaderBuilder builder;
        const std::unique_ptr<Json::CharReader> reader(builder.newCharReader());
        if (!reader->parse(rawData.c_str(), rawData.c_str() + rawJsonLength, &root,
            &err)) {
            pEdit->SetWindowTextW(_T("Fail Parsing Json String"));
            return;
        }

        Json::Value& val_response = root["response"];
        const int numFound = val_response["numFound"].asInt();

        pTmpBuff = new char[200];
        sprintf_s(pTmpBuff, 200, "numFound: %d \r\n\r\n", numFound);
        strTmp = pTmpBuff;
        strResult += strTmp;
        delete[] pTmpBuff;


        strResult += "[id]s:\r\n";
        Json::Value& val_docs = val_response["docs"];
        for (int index = 0; index < (int)val_docs.size(); ++index) {
            std::string strID = val_docs[index]["id"].asString();
            strTmp = "   ";
            strTmp += strID;
            strTmp += "\r\n";
            
            strResult += strTmp;

            Json::Value& val_texts = val_docs[index]["segments.text"];
            for (int idx_doc = 0; idx_doc < (int)val_texts.size(); ++idx_doc) {
                strTmp = val_texts[idx_doc].asString();

                int nSize = (int)strTmp.size();

                pTmpBuff = new char[nSize + 30];
                sprintf_s(pTmpBuff, nSize + 30, "      '%s'\r\n", strTmp.c_str());
                strTmp = pTmpBuff;
                strResult += strTmp;
                delete[] pTmpBuff;
            }
            strResult += "\r\n";
        }

        ::SetWindowTextA(pEdit->m_hWnd, strResult.c_str());
    }
}

//.*======================================================================
//.func: OnBnClickedBtnFlask1
//.desc:
//.
void CMFCtestCurlDlg::OnBnClickedBtnFlask1()
{
    SendRequest sendReq;
    std::string strResponse;

    std::string strServerUrl = GD_SERVER_ADDR;
    strServerUrl += "/hello";

    bool bRet = sendReq.do_request(strServerUrl.c_str(), strResponse);
    if (bRet == true) {

        std::string strTag = "Server is Activated. \r\n";
        strTag += strResponse;
        print_query_result(strTag, TRUE);
    }
    else {
        strResponse = "Server is Deactivated. !";
        print_query_result(strResponse, TRUE);
    }
}


//.*======================================================================
//.func: OnBnClickedBtnFlask2
//.desc:
//.
void CMFCtestCurlDlg::OnBnClickedBtnFlask2()
{
    SendRequest         sendReq;
    CBuildQueryString   buildQueryString;
    std::string strResponse;
        

    // JSON data to be sent in the POST request
    std::string jsonData = buildQueryString.do_building(this);
    std::string strServerUrl = GD_SERVER_ADDR;
    strServerUrl += "/q";

    bool bRet = sendReq.do_request_with_json(strServerUrl.c_str(), jsonData, strResponse);

    if (bRet == true) {
        print_query_result(strResponse, FALSE);
    }
    else {
        strResponse = "Fail query response.";
        print_query_result(strResponse, TRUE);
    }
}

//.EOF

