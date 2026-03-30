
// Esp32FlashDownloadToolDlg.h: 头文件
//

#pragma once
//#include "CPagePython.h"
//#include "CPageConda.h"

#define WM_APPEND_LOG (WM_USER + 1001)
#define WM_ENABLE_BURN_BUTTON (WM_USER + 1002)

// 定义线程参数结构体
struct BURN_THREAD_PARAM
{
	CWnd* pMainWnd;         // 主窗口指针，用于发送消息
	CString strCommands[2]; // 烧录相关命令字符串
};

// 定义日志类型枚举
enum LogType
{
	Info,      // 普通
	Success,   // 成功
	Error,     // 错误
	Warning    // 警告
};

// CEsp32FlashDownloadToolDlg 对话框
class CEsp32FlashDownloadToolDlg : public CDialogEx
{
// 构造
public:
	CEsp32FlashDownloadToolDlg(CWnd* pParent = nullptr);	// 标准构造函数

// 对话框数据
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_ESP32FLASHDOWNLOADTOOL_DIALOG };
#endif

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);	// DDX/DDV 支持


// 实现
protected:
	HICON m_hIcon;

	// 生成的消息映射函数
	virtual BOOL OnInitDialog();
	afx_msg void OnSysCommand(UINT nID, LPARAM lParam);
	afx_msg void OnPaint();
	afx_msg HCURSOR OnQueryDragIcon();
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	LRESULT OnAppendLog(WPARAM wParam, LPARAM lParam);
	LRESULT OnEnableBurnButton(WPARAM wParam, LPARAM lParam);
	DECLARE_MESSAGE_MAP()
private:
	CToolTipCtrl m_ToolTip;  // 工具提示控件
	CComboBox m_ComboChipClass;
	CComboBox m_ComboCommPort;
	CComboBox m_ComboInterpreterType;
	CButton m_ButtonSelectFirmware;
	CButton m_ButtonReloadPort;
	CRichEditCtrl m_RichEditLog;

	//CWnd* pContainer; // 指向加载PropertyPage的容器
	// 指向当前活动页面的指针
	//CDialogEx* m_pCurrentPage;

	//// 具体的页面对象实例 (或者用指针动态 new)
	//CPagePython m_pagePython;
	//CPageConda m_pageConda;

	//// 记录显示区域的矩形
	//CRect m_rectDisplayArea;

	CString m_strFirmwareFolder;

	void AdjustLayout();
	void AppendFormattedLog(const CString& strText, int nSizePoints, COLORREF crColor);
	void AppendLog(LogType type, const CString& strText);
	//void AppendLogText(const CString& strText, COLORREF crColor = RGB(0, 0, 0));
	CString BrowseForDirectory(CWnd* pParent, const CString& strTitle);
	//UINT BurnThreadProc(LPVOID pParam);
	bool ExtractResourceToFile(int nID, LPCTSTR lpType, LPCTSTR lpFilePath);
	void FillComPortList(CComboBox* pCombo);
	void IsEnableKeyControls(BOOL isEnable = TRUE);
	//BOOL RunEsptoolCommand(const CString& strCommand, CString& strOutput);
	void SwitchPage(int nIndex);

public:
	afx_msg void OnBnClickedButtonSelectFirmware();
	afx_msg void OnCbnSelchangeComboInterpretertype();
	afx_msg void OnBnClickedButtonBurning();
	afx_msg void OnBnClickedButtonReloadport();

};
