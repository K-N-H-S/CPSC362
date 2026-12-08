// CPage2Dlg.cpp : implementation file
//

#include "pch.h"
#include "CPSC362.h"
#include "CPage2Dlg.h"
#include "afxdialogex.h"
#include "COrderedCoursesDlg.h"
#include <atlconv.h>


// CPage2Dlg dialog

IMPLEMENT_DYNAMIC(CPage2Dlg, CDialogEx)

CPage2Dlg::CPage2Dlg(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_DIALOG2, pParent)
{

}

CPage2Dlg::~CPage2Dlg()
{
}

void CPage2Dlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
}

void CPage2Dlg::SetStudentInfo
(
    const CString& name,
    const CString& major)
{
    m_name = name;
    m_major = major;

    if (GetSafeHwnd() != nullptr)
    {
        SetDlgItemText(IDC_STATIC_NAME, m_name);
        SetDlgItemText(IDC_STATIC_MAJOR, m_major);
    }
}


void CPage2Dlg::SetAvailableCourses(
    const map<string, Course>& courses)
{
    // Find the Group Box
    CWnd* pGroup = GetDlgItem(IDC_GROUP_CLASSES);

    if (pGroup == nullptr)
        return;

    CRect groupRect;
    pGroup->GetWindowRect(&groupRect);

    ScreenToClient(&groupRect);

    // Position the checklist inside the Group Box
    CRect listRect(
        groupRect.left + 12,
        groupRect.top + 25,
        groupRect.right - 12,
        groupRect.bottom - 12
    );

    // Create the checklist only once
    if (m_courseList.GetSafeHwnd() == nullptr)
    {
        m_courseList.Create(
            WS_CHILD |
            WS_VISIBLE |
            WS_VSCROLL |
            WS_TABSTOP |
            LBS_OWNERDRAWFIXED |
            LBS_HASSTRINGS |
            LBS_NOINTEGRALHEIGHT,
            listRect,
            this,
            5000
        );
    }
    else
    {
        m_courseList.SetWindowPos(
            nullptr,
            listRect.left,
            listRect.top,
            listRect.Width(),
            listRect.Height(),
            SWP_NOZORDER
        );
    }

    // Remove previously populated courses
    m_courseList.ResetContent();

    // Populate available courses
    for (const auto& entry : courses)
    {
        CString courseName(
            CA2W(entry.first.c_str())
        );

        int index = m_courseList.AddString(courseName);

        if (index != LB_ERR)
        {
            m_courseList.SetCheck(
                index,
                BST_UNCHECKED
            );
        }
    }
}

BEGIN_MESSAGE_MAP(CPage2Dlg, CDialogEx)
    ON_WM_CTLCOLOR()
    ON_BN_CLICKED(IDC_BUTTON_ORDER_CLASSES, &CPage2Dlg::OnBnClickedOrderClasses)
END_MESSAGE_MAP()

HBRUSH CPage2Dlg::OnCtlColor(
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

void CPage2Dlg::SetCourseManager(
    CourseManager* manager)
{
    m_courseManager = manager;
}


void CPage2Dlg::OnBnClickedOrderClasses()
{
    if (m_courseManager == nullptr)
        return;

    vector<string> selectedCourses;

    // Get selected courses from the checklist
    int count = m_courseList.GetCount();

    for (int i = 0; i < count; i++)
    {
        if (m_courseList.GetCheck(i) == BST_CHECKED)
        {
            CString courseName;

            m_courseList.GetText(i, courseName);

            CT2A converted(courseName);

            selectedCourses.push_back(
                (LPCSTR)converted
            );
        }
    }

    // Check if any courses were selected
    if (selectedCourses.empty())
    {
        AfxMessageBox(
            _T("Please select at least one course.")
        );

        return;
    }

    // Calculate prerequisite order
    vector<string> orderedCourses;

    if (!m_courseManager->GetPrerequisiteOrder(
        selectedCourses,
        orderedCourses))
    {
        AfxMessageBox(
            _T("Unable to order courses. ")
            _T("Check for circular dependencies.")
        );

        return;
    }

    // Open the new results dialog
    COrderedCoursesDlg dlg(this);

    // Pass the ordered courses
    dlg.SetCourses(orderedCourses);

    // Display the dialog
    dlg.DoModal();
}

