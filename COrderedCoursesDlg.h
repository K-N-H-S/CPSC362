#pragma once

#include <vector>
#include <string>

using namespace std;

class COrderedCoursesDlg : public CDialogEx
{
    DECLARE_DYNAMIC(COrderedCoursesDlg)

public:
    COrderedCoursesDlg(CWnd* pParent = nullptr);

    virtual ~COrderedCoursesDlg();

    void SetCourses(const vector<string>& courses);

protected:
    virtual void DoDataExchange(CDataExchange* pDX);

    virtual BOOL OnInitDialog();

    DECLARE_MESSAGE_MAP()

private:
    vector<string> m_orderedCourses;

public:
    afx_msg void OnBnClickedClose();
};