#pragma once
#include "afxdialogex.h"


// CPageConda 对话框

class CPageConda : public CDialogEx
{
	DECLARE_DYNAMIC(CPageConda)

public:
	CPageConda(CWnd* pParent = nullptr);   // 标准构造函数
	virtual ~CPageConda();

// 对话框数据
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_PROPPAGE_CONDA };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持

	DECLARE_MESSAGE_MAP()
public:
	virtual BOOL OnInitDialog();
	afx_msg void OnBnClickedButtonOpencondaexe();
private:
	CString m_strCondaPath;
};
