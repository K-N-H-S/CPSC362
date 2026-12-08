#pragma once
#include "CourseManager.h"
#include <memory>


// CPage2Dlg dialog

class CPage2Dlg : public CDialogEx
{
	DECLARE_DYNAMIC(CPage2Dlg)

public:
	CPage2Dlg(CWnd* pParent = nullptr);   // standard constructor
	virtual ~CPage2Dlg();
	void SetStudentInfo(const CString& name, const CString& major);
	void SetAvailableCourses(const map<string, Course>& courses);
	void SetCourseManager(CourseManager* manager);

	afx_msg void OnBnClickedOrderClasses();

// Dialog Data
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_DIALOG2 };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual void OnOK() {}; // Stop Enter key from returning user to welcome screen at innappropriate time
	afx_msg HBRUSH OnCtlColor(
		CDC* pDC,
		CWnd* pWnd,
		UINT nCtlColor);

	DECLARE_MESSAGE_MAP()

private:
	CString m_name;
	CString m_major;
	//vector<unique_ptr<CButton>> m_courseButtons;
	CourseManager* m_courseManager = nullptr;
	CCheckListBox m_courseList;
};
