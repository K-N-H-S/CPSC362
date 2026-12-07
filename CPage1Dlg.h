#pragma once

// CPage1Dlg dialog

class CPage1Dlg : public CDialogEx
{
    DECLARE_DYNAMIC(CPage1Dlg)

public:
    CPage1Dlg(CWnd* pParent = nullptr);
    virtual ~CPage1Dlg();

#ifdef AFX_DESIGN_TIME
    enum { IDD = IDD_DIALOG1 };
#endif

    // Student information
    CString m_name;
    CComboBox m_major;

protected:
    virtual void DoDataExchange(CDataExchange* pDX);
    virtual BOOL OnInitDialog();
    virtual void OnOK() {}; // Stop Enter key from returning user to welcome screen at innappropriate time
    virtual BOOL PreTranslateMessage(MSG* pMsg); // Allow enter key as valid input for user input submission
    afx_msg HBRUSH OnCtlColor(
        CDC* pDC,
        CWnd* pWnd,
        UINT nCtlColor);

    DECLARE_MESSAGE_MAP()

public:
    afx_msg void OnBnClickedEnter();
    CComboBox m_comboInput;
};
