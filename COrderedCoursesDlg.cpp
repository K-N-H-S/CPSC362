#include "pch.h"
#include "CPSC362.h"
#include "COrderedCoursesDlg.h"
#include "afxdialogex.h"

#include <atlconv.h>

IMPLEMENT_DYNAMIC(
    COrderedCoursesDlg,
    CDialogEx
)

COrderedCoursesDlg::COrderedCoursesDlg(
    CWnd* pParent
)
    : CDialogEx(IDD_DIALOG3, pParent)
{
}

COrderedCoursesDlg::~COrderedCoursesDlg()
{
}

void COrderedCoursesDlg::DoDataExchange(
    CDataExchange* pDX
)
{
    CDialogEx::DoDataExchange(pDX);
}

void COrderedCoursesDlg::SetCourses(
    const vector<string>& courses
)
{
    m_orderedCourses = courses;
}

BOOL COrderedCoursesDlg::OnInitDialog()
{
    CDialogEx::OnInitDialog();

    CListBox* pList = (CListBox*)
        GetDlgItem(IDC_LIST_ORDERED_CLASSES);

    if (pList != nullptr)
    {
        int number = 1;

        for (const auto& course : m_orderedCourses)
        {
            CString courseName(CA2W(course.c_str()));

            CString displayText;

            displayText.Format(_T("%d. %s"), number++, courseName.GetString());

            pList->AddString(displayText);
        }
    }

    return TRUE;
}

void COrderedCoursesDlg::OnBnClickedClose()
{
    EndDialog(IDCANCEL);
}

BEGIN_MESSAGE_MAP(
    COrderedCoursesDlg,
    CDialogEx
)

ON_BN_CLICKED(IDC_BUTTON_CLOSE, &COrderedCoursesDlg::OnBnClickedClose)

END_MESSAGE_MAP()