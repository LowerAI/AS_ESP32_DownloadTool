
// Esp32FlashDownloadToolDlg.h: 头文件
//

#pragma once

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
	afx_msg void OnBnClickedButtonSelectFirmware();
	afx_msg void OnBnClickedButtonBurning();
	afx_msg void OnBnClickedButtonReloadport();
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	LRESULT OnAppendLog(WPARAM wParam, LPARAM lParam);
	LRESULT OnEnableBurnButton(WPARAM wParam, LPARAM lParam);
	DECLARE_MESSAGE_MAP()

private:
	CToolTipCtrl m_ToolTip;  // 工具提示控件
	CButton m_ButtonSelectFirmware;
	CComboBox m_ComboChipClass;
	CComboBox m_ComboCommPort;
	CButton m_ButtonReloadPort;
	CRichEditCtrl m_RichEditLog;

	CString m_strFirmwareFolder;
	const CString m_strMemo = _T("1.本工具内置有esptool.exe，无需再安装标准Python环境和esptool库\n2.官方固件解压后请勿修改bootloader.bin、partitions.bin、firmware.bin的名称或移动他们的位置，以免选择固件目录时验证失败\n3.本工具无法自动驱使esp32芯片进入boot模式，请按官方要求手动进入boot模式\n4.esp32-s3的蓝牙与USB两种模式烧录命令相同，因此未做区分");

	void AppendFormattedLog(const CString& strText, int nSizePoints, COLORREF crColor);
	void AppendLog(LogType type, const CString& strText);
	CString BrowseForDirectory(CWnd* pParent, const CString& strTitle);
	void DrawAutoWrapText(CDC* pDC, UINT nGroupBoxID, const CString& strText);
	bool ExtractResourceToFile(int nID, LPCTSTR lpType, LPCTSTR lpFilePath);
	void FillComPortList(CComboBox* pCombo);
	CString GetSelectedPort(CComboBox* pComboBox);
	void InitGUIData();
	void IsEnableKeyControls(BOOL isEnable = TRUE);
	
};
