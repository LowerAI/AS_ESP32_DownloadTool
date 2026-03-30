#pragma once
#include "afxdialogex.h"


// CPagePython 对话框

class CPagePython : public CDialogEx
{
	DECLARE_DYNAMIC(CPagePython)

public:
	CPagePython(CWnd* pParent = nullptr);   // 标准构造函数
	virtual ~CPagePython();

// 对话框数据
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_PROPPAGE_PYTHON };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持

	DECLARE_MESSAGE_MAP()

private:
	CString m_strPythonPath;

	void InitData();
	BOOL FindPythonExe(CString& strPath);
public:
	virtual BOOL OnInitDialog();

	afx_msg void OnBnClickedButtonOpenpythonexe();
};
