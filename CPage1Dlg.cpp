// CPage1Dlg.cpp : implementation file
//

#include "pch.h"
#include "CPSC362.h"
#include "CPSC362Dlg.h"
#include "CPage1Dlg.h"
#include "afxdialogex.h"


// CPage1Dlg dialog

IMPLEMENT_DYNAMIC(CPage1Dlg, CDialogEx)

CPage1Dlg::CPage1Dlg(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_DIALOG1, pParent)
{

}

CPage1Dlg::~CPage1Dlg()
{
}

BOOL CPage1Dlg::OnInitDialog()
{
    CDialogEx::OnInitDialog();

    m_comboInput.AddString(_T("Computer Science"));
    m_comboInput.AddString(_T("Biology"));
    m_comboInput.AddString(_T("Chemistry"));
    m_comboInput.AddString(_T("Physics"));
    m_comboInput.AddString(_T("Biochemistry"));
    m_comboInput.AddString(_T("Geology"));
    m_comboInput.AddString(_T("Pure Mathematics"));
    m_comboInput.AddString(_T("Statistics"));
    //m_comboInput.AddString(_T("Actuarial Science"));
    m_comboInput.AddString(_T("Applied Mathematics"));
    m_comboInput.AddString(_T("Teaching Mathematics"));
    m_comboInput.AddString(_T("Mechanical Engineering"));
    m_comboInput.AddString(_T("Electrical Engineering"));
    m_comboInput.AddString(_T("Computer Engineering"));
    m_comboInput.AddString(_T("Engineering"));

    m_comboInput.SetCurSel(0);

    return TRUE;
}

void CPage1Dlg::DoDataExchange(CDataExchange* pDX)
{
    CDialogEx::DoDataExchange(pDX);
    DDX_Control(pDX, IDC_COMBO1, m_comboInput);
}

void CPage1Dlg::OnBnClickedEnter()
{
    GetDlgItemText(IDC_EDIT_NAME, m_name);

    CString major;
    int index = m_comboInput.GetCurSel();

    if (index != CB_ERR)
    {
        m_comboInput.GetLBText(index, major);
    }

    m_name.Trim();
    major.Trim();

    if (m_name.IsEmpty() || major.IsEmpty())
    {
        AfxMessageBox(_T("Please enter your name and major."));
        return;
    }

    CCPSC362Dlg* pMain =
        DYNAMIC_DOWNCAST(CCPSC362Dlg, GetParent());

    if (pMain != nullptr)
    {
        pMain->ShowClassPage(m_name, major);
    }
}

BEGIN_MESSAGE_MAP(CPage1Dlg, CDialogEx)
	ON_BN_CLICKED(IDC_BUTTON1, &CPage1Dlg::OnBnClickedEnter)
    ON_WM_CTLCOLOR()
END_MESSAGE_MAP()

//Function for darker colors

/*HBRUSH CPage1Dlg::OnCtlColor(
    CDC* pDC,
    CWnd* pWnd,
    UINT nCtlColor)
{
    static CBrush blueBrush(RGB(190, 225, 250));

    if (nCtlColor == CTLCOLOR_DLG)
    {
        return (HBRUSH)blueBrush.GetSafeHandle();
    }

    if (nCtlColor == CTLCOLOR_STATIC)
    {
        pDC->SetTextColor(RGB(255, 255, 255));
        pDC->SetBkMode(TRANSPARENT);

        return (HBRUSH)blueBrush.GetSafeHandle();
    }

    return CDialogEx::OnCtlColor(
        pDC, pWnd, nCtlColor);
}*/

//Function for lighter colors

HBRUSH CPage1Dlg::OnCtlColor(
    CDC* pDC,
    CWnd* pWnd,
    UINT nCtlColor)
{
    HBRUSH hbr = CDialogEx::OnCtlColor(
        pDC, pWnd, nCtlColor);

    if (nCtlColor == CTLCOLOR_DLG)
    {
        static CBrush blueBrush(RGB(190, 220, 250));
        return blueBrush;
    }

    return hbr;
}


// CPage1Dlg message handlers

BOOL CPage1Dlg::PreTranslateMessage(MSG* pMsg) // Allow enter key as valid input for user input submission
{
	if (pMsg->message == WM_KEYDOWN && pMsg->wParam == VK_RETURN) // If enter key is pressed
	{
		
		OnBnClickedEnter(); // Submit button is clicked
		return TRUE; // Input has been handled
	}
	return CDialogEx::PreTranslateMessage(pMsg); // Back to normal
}