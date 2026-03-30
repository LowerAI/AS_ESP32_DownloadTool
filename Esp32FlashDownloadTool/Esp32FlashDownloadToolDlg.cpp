
// Esp32FlashDownloadToolDlg.cpp: 实现文件
//

#include "pch.h"
#include "framework.h"
#include "Esp32FlashDownloadTool.h"
#include "Esp32FlashDownloadToolDlg.h"
#include "afxdialogex.h"
#include <shlobj.h>
#include <vector>

#ifdef _DEBUG
#define new DEBUG_NEW
#endif


// 用于应用程序“关于”菜单项的 CAboutDlg 对话框

class CAboutDlg : public CDialogEx
{
public:
	CAboutDlg();

// 对话框数据
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_ABOUTBOX };
#endif

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持

// 实现
protected:
	DECLARE_MESSAGE_MAP()
};

CAboutDlg::CAboutDlg() : CDialogEx(IDD_ABOUTBOX)
{
}

void CAboutDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
}

BEGIN_MESSAGE_MAP(CAboutDlg, CDialogEx)
END_MESSAGE_MAP()


// CEsp32FlashDownloadToolDlg 对话框
UINT BurnThreadProc(LPVOID pParam);
BOOL RunEsptoolCommand(CWnd* pDlg, const CString& strCommand, CString& strOutput);

CEsp32FlashDownloadToolDlg::CEsp32FlashDownloadToolDlg(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_ESP32FLASHDOWNLOADTOOL_DIALOG, pParent)
	, m_strFirmwareFolder(_T(""))
{
	m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
}

void CEsp32FlashDownloadToolDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Text(pDX, IDC_EDIT_FIRMWAREFOLDER, m_strFirmwareFolder);
	DDX_Control(pDX, IDC_BUTTON_SELECTFIRMWARE, m_ButtonSelectFirmware);
	DDX_Control(pDX, IDC_COMBO_CHIPCLASS, m_ComboChipClass);
	DDX_Control(pDX, IDC_COMBO_COMMPORT, m_ComboCommPort);
	DDX_Control(pDX, IDC_BUTTON_RELOADPORT, m_ButtonReloadPort);
	DDX_Control(pDX, IDC_COMBO_INTERPRETERTYPE, m_ComboInterpreterType);
	DDX_Control(pDX, IDC_RICHEDIT_ECHO, m_RichEditLog);
}

BEGIN_MESSAGE_MAP(CEsp32FlashDownloadToolDlg, CDialogEx)
	ON_WM_SYSCOMMAND()
	ON_WM_PAINT()
	ON_WM_QUERYDRAGICON()
	ON_MESSAGE(WM_APPEND_LOG, &CEsp32FlashDownloadToolDlg::OnAppendLog)
	ON_MESSAGE(WM_ENABLE_BURN_BUTTON, &CEsp32FlashDownloadToolDlg::OnEnableBurnButton)
	ON_BN_CLICKED(IDC_BUTTON_SELECTFIRMWARE, &CEsp32FlashDownloadToolDlg::OnBnClickedButtonSelectFirmware)
	ON_BN_CLICKED(IDC_BUTTON_RELOADPORT, &CEsp32FlashDownloadToolDlg::OnBnClickedButtonReloadport)
	ON_CBN_SELCHANGE(IDC_COMBO_INTERPRETERTYPE, &CEsp32FlashDownloadToolDlg::OnCbnSelchangeComboInterpretertype)
	ON_BN_CLICKED(IDC_BUTTON_BURNING, &CEsp32FlashDownloadToolDlg::OnBnClickedButtonBurning)
END_MESSAGE_MAP()


#pragma region CEsp32FlashDownloadToolDlg 消息处理程序

BOOL CEsp32FlashDownloadToolDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// 将“关于...”菜单项添加到系统菜单中。

	// IDM_ABOUTBOX 必须在系统命令范围内。
	ASSERT((IDM_ABOUTBOX & 0xFFF0) == IDM_ABOUTBOX);
	ASSERT(IDM_ABOUTBOX < 0xF000);

	CMenu* pSysMenu = GetSystemMenu(FALSE);
	if (pSysMenu != nullptr)
	{
		BOOL bNameValid;
		CString strAboutMenu;
		bNameValid = strAboutMenu.LoadString(IDS_ABOUTBOX);
		ASSERT(bNameValid);
		if (!strAboutMenu.IsEmpty())
		{
			pSysMenu->AppendMenu(MF_SEPARATOR);
			pSysMenu->AppendMenu(MF_STRING, IDM_ABOUTBOX, strAboutMenu);
		}
	}

	// 设置此对话框的图标。  当应用程序主窗口不是对话框时，框架将自动
	//  执行此操作
	SetIcon(m_hIcon, TRUE);			// 设置大图标
	SetIcon(m_hIcon, FALSE);		// 设置小图标

	// TODO: 在此添加额外的初始化代码
	m_ComboChipClass.AddString(_T("esp32-c3"));
	m_ComboChipClass.AddString(_T("esp32-pico32"));
	m_ComboChipClass.AddString(_T("esp32-s2"));
	m_ComboChipClass.AddString(_T("esp32-s3"));
	m_ComboChipClass.SelectString(-1, _T("esp32-s3"));

	//m_ComboCommPort.AddString(_T("ble"));
	//m_ComboCommPort.AddString(_T("usb"));
	//m_ComboCommPort.SelectString(-1, _T("ble"));
	FillComPortList(&m_ComboCommPort);

	//m_ComboInterpreterType.AddString(_T("Python"));
	//m_ComboInterpreterType.AddString(_T("Conda"));
	//m_ComboInterpreterType.AddString(_T("Poetry"));
	//m_ComboInterpreterType.AddString(_T("uv"));
	//m_ComboInterpreterType.AddString(_T("Hatch"));

	//// 获取 Container 的位置
	//pContainer = GetDlgItem(IDC_STATIC_CONTAINER); // 假设 IDC_GROUP_BOX_CONTAINER 是你的 GroupBox
	//pContainer->GetWindowRect(&m_rectDisplayArea);
	//ScreenToClient(&m_rectDisplayArea);
	//pContainer->ShowWindow(SW_HIDE); // <--- 关键：把占位符藏起来！

	//// 稍微向内缩进一点，避免贴边 (可选)
	////m_rectDisplayArea.InflateRect(-5, 0, 0, 0);

	//int nIndex = m_ComboInterpreterType.SelectString(-1, _T("Conda"));
	//if (nIndex != CB_ERR)
	//{
	//	// 初始化显示第一个页面
	//	SwitchPage(nIndex);
	//}
	AdjustLayout();

	// 移除 ES_AUTOHSCROLL 样式 (这是导致不换行的罪魁祸首)
	m_RichEditLog.SetWordWrapMode(WBF_WORDWRAP | WBF_WORDBREAK);

#pragma region    释放 esptool.exe start
	// 1. 获取当前程序所在的目录
	CString strAppPath;
	GetModuleFileName(NULL, strAppPath.GetBuffer(MAX_PATH), MAX_PATH);
	strAppPath.ReleaseBuffer();
	strAppPath = strAppPath.Left(strAppPath.ReverseFind('\\'));

	// 2. 构造目标路径
	CString strExePath = strAppPath + _T("\\esptool.exe");

	// 3. 调用释放函数
	// 参数说明：资源ID, 资源类型, 目标路径
	// 注意：IDR_EXE1 是你第一步中看到的资源ID，EXE是你的自定义类型
	if (ExtractResourceToFile(IDR_EXE1, _T("EXE"), strExePath))
	{
		// 释放成功，可以在这里设置权限或直接调用
	}
	else
	{
		// 释放失败，提示用户或记录日志
	}
#pragma endregion 释放 esptool.exe end

#pragma region    设置悬浮提示 start
	// 创建 ToolTip 控件
	if (!m_ToolTip.Create(this, TTS_ALWAYSTIP | TTS_BALLOON))
	{
		TRACE(_T("ToolTip 创建失败\n"));
		return FALSE;
	}

	// 设置提示窗口颜色（可选）
	m_ToolTip.SetTipTextColor(RGB(10, 99, 250));      // 文字颜色
	m_ToolTip.SetTipBkColor(RGB(255, 255, 200));  // 背景颜色

	// 设置延迟时间（毫秒）
	m_ToolTip.SetDelayTime(TTDT_AUTOPOP, 5000);   // 显示时长
	m_ToolTip.SetDelayTime(TTDT_INITIAL, 500);    // 初始延迟（悬停多久后显示）
	m_ToolTip.SetDelayTime(TTDT_RESHOW, 100);     // 重复延迟

	// 为按钮添加提示信息
	// 方式1：使用控件 ID
	m_ToolTip.AddTool(&m_ButtonSelectFirmware, _T("选择固件文件"));
	m_ToolTip.AddTool(&m_ButtonReloadPort, _T("刷新串口列表"));
	m_ToolTip.AddTool(GetDlgItem(IDC_BUTTON_BURNING), _T("开始烧录固件到 ESP32"));
#pragma endregion 设置悬浮提示 end

	return TRUE;  // 除非将焦点设置到控件，否则返回 TRUE
}

void CEsp32FlashDownloadToolDlg::OnSysCommand(UINT nID, LPARAM lParam)
{
	if ((nID & 0xFFF0) == IDM_ABOUTBOX)
	{
		CAboutDlg dlgAbout;
		dlgAbout.DoModal();
	}
	else
	{
		CDialogEx::OnSysCommand(nID, lParam);
	}
}

// 如果向对话框添加最小化按钮，则需要下面的代码
//  来绘制该图标。  对于使用文档/视图模型的 MFC 应用程序，
//  这将由框架自动完成。
void CEsp32FlashDownloadToolDlg::OnPaint()
{
	if (IsIconic())
	{
		CPaintDC dc(this); // 用于绘制的设备上下文

		SendMessage(WM_ICONERASEBKGND, reinterpret_cast<WPARAM>(dc.GetSafeHdc()), 0);

		// 使图标在工作区矩形中居中
		int cxIcon = GetSystemMetrics(SM_CXICON);
		int cyIcon = GetSystemMetrics(SM_CYICON);
		CRect rect;
		GetClientRect(&rect);
		int x = (rect.Width() - cxIcon + 1) / 2;
		int y = (rect.Height() - cyIcon + 1) / 2;

		// 绘制图标
		dc.DrawIcon(x, y, m_hIcon);
	}
	else
	{
		CDialogEx::OnPaint();
	}
}

//当用户拖动最小化窗口时系统调用此函数取得光标显示。
HCURSOR CEsp32FlashDownloadToolDlg::OnQueryDragIcon()
{
	return static_cast<HCURSOR>(m_hIcon);
}

BOOL CEsp32FlashDownloadToolDlg::PreTranslateMessage(MSG* pMsg)
{
	// 转发消息给 ToolTip
	if (m_ToolTip.m_hWnd != NULL)
	{
		m_ToolTip.RelayEvent(pMsg);
	}

	return CDialogEx::PreTranslateMessage(pMsg);
}

LRESULT CEsp32FlashDownloadToolDlg::OnAppendLog(WPARAM wParam, LPARAM lParam)
{
	LogType logType = (LogType)wParam;
	CString* pText = (CString*)lParam;

	AppendLog(logType, *pText);

	delete pText;

	return 0;
}

LRESULT CEsp32FlashDownloadToolDlg::OnEnableBurnButton(WPARAM wParam, LPARAM lParam)
{
	//GetDlgItem(IDC_BUTTON_BURNING)->EnableWindow(TRUE);
	IsEnableKeyControls();
	return 0;
}
#pragma endregion

#pragma region    事件响应 start
// 烧录按钮点击事件响应
void CEsp32FlashDownloadToolDlg::OnBnClickedButtonBurning()
{
	// 刷机开始前禁用关键控件
	IsEnableKeyControls(FALSE);

	UpdateData(TRUE);  // 控件 → 变量
	if (m_strFirmwareFolder.Trim().IsEmpty())
	{
		m_RichEditLog.SetWindowText(_T("请先选择固件目录！"));
		IsEnableKeyControls();
		return;
	}

	if (m_ComboCommPort.GetCount() == 0)
	{
		m_RichEditLog.SetWindowText(_T("请先选择通信端口！"));
		IsEnableKeyControls();
		return;
	}

	DWORD dBaudRate = 921600;
	CString strOffset = _T("0x0");
	CString strCmd1, strCmd2, strResult, strChipClass, strCommPort, strBootloader, strPartitions, strFirmware;
	m_ComboChipClass.GetWindowText(strChipClass);
	m_ComboCommPort.GetWindowText(strCommPort);

	if (strChipClass.CompareNoCase(_T("esp32-c3")) == 0)
	{
		dBaudRate = 57600;
	}
	else if (strChipClass.CompareNoCase(_T("esp32-pico32")) == 0)
	{
		strChipClass = _T("esp32");
		dBaudRate = 115200;
		strOffset = _T("0x1000");
	}

	// 确保固件目录路径以 '\' 结尾
	if (m_strFirmwareFolder.Right(1) != _T("\\"))
	{
		m_strFirmwareFolder += _T("\\");
	}
	strBootloader = m_strFirmwareFolder + _T("bootloader.bin");
	strPartitions = m_strFirmwareFolder + _T("partitions.bin");
	strFirmware = m_strFirmwareFolder + _T("firmware.bin");
	strCmd1.Format(_T("--chip %s -p %s -b %u --before=no_reset --after=hard_reset write_flash %s %s 0x8000 %s 0x10000 %s"), strChipClass, strCommPort, dBaudRate, strOffset, strBootloader, strPartitions, strFirmware);
    strCmd2.Format(_T("-p %s run"), strCommPort);

	// 4. 准备线程参数
	BURN_THREAD_PARAM* pThreadData = new BURN_THREAD_PARAM;
	pThreadData->pMainWnd = this;          // 传入当前窗口指针
	pThreadData->strCommands[0] = strCmd1; // 传入下载命令
	pThreadData->strCommands[1] = strCmd2; // 传入复位命令

	// 5. 启动线程
	m_RichEditLog.SetWindowText(_T("")); // 清空日志
	AfxBeginThread(BurnThreadProc, pThreadData);

	// 刷机结束后启用关键控件
	//IsEnableKeyControls();
}

// 重载通信端口按钮点击事件响应
void CEsp32FlashDownloadToolDlg::OnBnClickedButtonReloadport()
{
	m_ComboCommPort.Clear();
	FillComPortList(&m_ComboCommPort);
}

// 选择固件按钮点击事件响应
void CEsp32FlashDownloadToolDlg::OnBnClickedButtonSelectFirmware()
{
	// 1. 调用自定义的目录选择函数
	CString strSelectedPath = BrowseForDirectory(this, _T("请选择包含 .bin 文件的目录"));

	if (strSelectedPath.IsEmpty())
	{
		return; // 用户取消或出错
	}

	// 确保路径以 '\' 结尾
	if (strSelectedPath.Right(1) != _T("\\"))
	{
		strSelectedPath += _T("\\");
	}

	// 2. 定义目标文件
	std::vector<CString> vTargetFiles = {
		_T("bootloader.bin"),
		_T("firmware.bin"),
		_T("partitions.bin")
	};

	std::vector<CString> vFoundFiles;

	// 3. 遍历目录 (逻辑与之前相同)
	CFileFind finder;
	CString strSearchPattern = strSelectedPath + _T("*.bin");

	BOOL bWorking = finder.FindFile(strSearchPattern);

	while (bWorking)
	{
		bWorking = finder.FindNextFile();

		if (finder.IsDots() || finder.IsDirectory())
			continue;

		CString strFileName = finder.GetFileName();
		CString strFileNameLower = strFileName;
		strFileNameLower.MakeLower();

		for (const auto& target : vTargetFiles)
		{
			CString targetLower = target;
			targetLower.MakeLower();

			if (strFileNameLower == targetLower)
			{
				// 检查是否已记录，避免重复
				bool alreadyFound = false;
				for (const auto& found : vFoundFiles)
				{
					if (found.CompareNoCase(target) == 0)
					{
						alreadyFound = true;
						break;
					}
				}

				if (!alreadyFound)
				{
					vFoundFiles.push_back(target);
				}
				break;
			}
		}
	}
	finder.Close();

	// 4. 检查缺失文件并提示
	std::vector<CString> vMissingFiles;
	for (const auto& target : vTargetFiles)
	{
		bool bFound = false;
		for (const auto& found : vFoundFiles)
		{
			if (found.CompareNoCase(target) == 0)
			{
				bFound = true;
				break;
			}
		}
		if (!bFound)
		{
			vMissingFiles.push_back(target);
		}
	}

	if (!vMissingFiles.empty())
	{
		CString strMsg = _T("在目录中发现缺少以下必要文件：\n\n");
		for (size_t i = 0; i < vMissingFiles.size(); ++i)
		{
			strMsg += _T("- ") + vMissingFiles[i] + _T("\n");
		}
		strMsg += _T("\n请确保这 3 个文件都存在于该目录下。");
		//AfxMessageBox(strMsg, MB_ICONWARNING | MB_OK);
		m_RichEditLog.SetWindowText(strMsg);
	}
	else
	{
		CString strSuccessMsg;
		strSuccessMsg.Format(_T("验证成功！\n路径：%s\n所有必要文件已就绪。"), strSelectedPath);
		//AfxMessageBox(strSuccessMsg, MB_ICONINFORMATION | MB_OK);
		m_RichEditLog.SetWindowText(strSuccessMsg);

		// TODO: 执行后续操作，如保存路径
		m_strFirmwareFolder = strSelectedPath;
		UpdateData(FALSE);
	}
}

// Python解释器选中项变更事件响应
void CEsp32FlashDownloadToolDlg::OnCbnSelchangeComboInterpretertype()
{
	// TODO: 在此添加控件通知处理程序代码
	int nSel = m_ComboInterpreterType.GetCurSel();
	SwitchPage(nSel);
}
#pragma endregion 事件响应 end

#pragma region    私有方法 start
// 隐藏Python解释器界面，并调整对话框高度
void CEsp32FlashDownloadToolDlg::AdjustLayout()
{
	// 1. 隐藏 Python 解释器 Group Box
	CWnd* pGroupBox = GetDlgItem(IDC_STATIC_PYTHONINTERPRETER); // 替换为实际的 Group Box ID
	if (pGroupBox == NULL)
	{
		return;
	}

	pGroupBox->ShowWindow(SW_HIDE);
	CWnd* pStaticInterpreterType = GetDlgItem(IDC_STATIC_INTERPRETERTYPE); // 替换为回显框 ID
	CWnd* pComboInterpreterType = GetDlgItem(IDC_COMBO_INTERPRETERTYPE); // 替换为烧录按钮 ID
	CWnd* pStaticConatiner = GetDlgItem(IDC_STATIC_CONTAINER);
	pStaticInterpreterType->ShowWindow(SW_HIDE);
	pComboInterpreterType->ShowWindow(SW_HIDE);
	pStaticConatiner->ShowWindow(SW_HIDE);

	// 2. 获取下方控件（回显框和按钮）
	CWnd* pGroupECHO = GetDlgItem(IDC_STATIC_ECHO); // 替换为回显组合框 ID
	CWnd* pRicheditECHO = GetDlgItem(IDC_RICHEDIT_ECHO); // 替换为回显框 ID
	CWnd* pButtonBurning = GetDlgItem(IDC_BUTTON_BURNING); // 替换为烧录按钮 ID
	CWnd* pButtonCancel = GetDlgItem(IDC_BUTTON_CANCEL); // 替换为取消按钮 ID（如有）

	// --- 2.1 处理 Group Box 的高度 ---
	CRect rectGroupBox;
	pGroupBox->GetWindowRect(&rectGroupBox);
	ScreenToClient(&rectGroupBox);

	// --- 2.2 处理回显框 (Edit) ---
	CRect rectGroup;
	pGroupECHO->GetWindowRect(&rectGroup);
	ScreenToClient(&rectGroup);
	int nGap = rectGroupBox.Height(); // 这里直接使用前面获取的高度
	rectGroup.OffsetRect(0, -nGap);
	pGroupECHO->MoveWindow(&rectGroup);

	// --- 2.3 处理烧录按钮 ---
	CRect rectEdit;
	pRicheditECHO->GetWindowRect(&rectEdit);
	ScreenToClient(&rectEdit);
	rectEdit.OffsetRect(0, -nGap);
	pRicheditECHO->MoveWindow(&rectEdit);

	if (pButtonBurning) // 建议加个空指针判断
	{
		CRect rectBtnBurn;
		pButtonBurning->GetWindowRect(&rectBtnBurn);
		ScreenToClient(&rectBtnBurn);
		rectBtnBurn.OffsetRect(0, -nGap);
		pButtonBurning->MoveWindow(&rectBtnBurn);
	}

	// --- 2.4 处理取消按钮 (同理) ---
	if (pButtonCancel) // 建议加个空指针判断
	{
		CRect rectBtnCancel;
		pButtonCancel->GetWindowRect(&rectBtnCancel);
		ScreenToClient(&rectBtnCancel);
		rectBtnCancel.OffsetRect(0, -nGap);
		pButtonCancel->MoveWindow(&rectBtnCancel);
	}

	CRect rectDlg;
	GetWindowRect(&rectDlg); // 获取当前对话框的屏幕坐标

	// 计算新的高度：原高度 - Group Box的高度
	int newHeight = rectDlg.Height() - nGap;

	// 移动并调整窗口大小
	// 参数：x, y, width, height, bRepaint
	MoveWindow(rectDlg.left, rectDlg.top, rectDlg.Width(), newHeight, TRUE);
}

// 追加输出格式化后的日志
void CEsp32FlashDownloadToolDlg::AppendFormattedLog(const CString& strText, int nSizePoints, COLORREF crColor)
{
	// 1. 锁定窗口重绘，防止闪烁
	m_RichEditLog.LockWindowUpdate();

	// 2. 获取当前文本长度，以便定位到末尾
	int nLength = m_RichEditLog.GetWindowTextLength();

	// 3. 设置选择范围为末尾（用于设置颜色或插入）
	m_RichEditLog.SetSel(nLength, nLength);

	// 4. 设置字体颜色 (可选)
	CHARFORMAT2 cf{};
	cf.cbSize = sizeof(CHARFORMAT2);
	cf.dwMask = CFM_COLOR;
	cf.crTextColor = crColor;
	cf.yHeight = nSizePoints * 20;  // 转换为 twips
	m_RichEditLog.SetSelectionCharFormat(cf);

	// 5. 插入文本
	m_RichEditLog.ReplaceSel(strText);

	// 6. 滚动到底部
	// 获取总行数
	int nLineCount = m_RichEditLog.GetLineCount();
	// 滚动到最后一行
	m_RichEditLog.LineScroll(0, nLineCount);

	// 7. 解除锁定并刷新
	m_RichEditLog.UnlockWindowUpdate();
	m_RichEditLog.Invalidate();
}

// 追加日志
void CEsp32FlashDownloadToolDlg::AppendLog(LogType type, const CString& strText)
{
	switch (type)
	{
	case LogType::Success:
		// 绿色显示
		AppendFormattedLog(strText, 10, RGB(0, 128, 0));
		break;
	case LogType::Error:
		// 红色显示
		AppendFormattedLog(strText, 10, RGB(255, 0, 0));
		break;
	case LogType::Warning:
		// 橙色显示
		AppendFormattedLog(strText, 10, RGB(255, 128, 0));
		break;
	default:
		// 默认黑色
		AppendFormattedLog(strText, 10, RGB(0, 0, 0));
		break;
	}
}

// 辅助函数：打开选择文件夹对话框
// 返回选中的路径，如果用户取消则返回空字符串
CString CEsp32FlashDownloadToolDlg::BrowseForDirectory(CWnd* pParent, const CString& strTitle)
{
	CString strPath = _T("");

	// 初始化 BROWSEINFO 结构
	BROWSEINFO bi = { 0 };
	bi.ulFlags = BIF_RETURNONLYFSDIRS | BIF_NEWDIALOGSTYLE; // 只返回文件系统目录，使用新风格界面
	bi.lpszTitle = strTitle;
	bi.hwndOwner = pParent ? pParent->GetSafeHwnd() : NULL;

	// 调用 API
	LPITEMIDLIST pidl = SHBrowseForFolder(&bi);

	if (pidl != NULL)
	{
		// 获取路径的最大长度
		TCHAR path[MAX_PATH] = { 0 };

		// 将 ITEMIDLIST 转换为文件路径
		if (SHGetPathFromIDList(pidl, path))
		{
			strPath = path;
		}

		// 释放内存 (非常重要，由 IMalloc 接口分配)
		IMalloc* imalloc = nullptr;
		if (SUCCEEDED(SHGetMalloc(&imalloc)))
		{
			imalloc->Free(pidl);
			imalloc->Release();
		}
	}

	return strPath;
}

// 烧录线程
UINT BurnThreadProc(LPVOID pParam)
{
	// 1. 解析传入的参数
	BURN_THREAD_PARAM* pParams = (BURN_THREAD_PARAM*)pParam;
	if (!pParams) return -1;

	// 提取数据和指针
	CWnd* pDlg = pParams->pMainWnd;
	CString strCmd1 = pParams->strCommands[0];
	CString strCmd2 = pParams->strCommands[1];

	// 2. 释放参数内存（因为是在主线程 new 出来的，这里用完即删）
	delete pParams;

	// --- 烧录逻辑开始 ---

	// 发送开始消息
	CString* pLog = new CString(_T("开始执行烧录命令\r\n"));
	pDlg->PostMessage(WM_APPEND_LOG, LogType::Info, (LPARAM)pLog);

	CString strOutput;
	// 发送烧录命令
	if (RunEsptoolCommand(pDlg, strCmd1, strOutput))
	{
		pLog = new CString(_T("\r\n>>> 烧录成功！\r\n"));
		pDlg->PostMessage(WM_APPEND_LOG, LogType::Success, (LPARAM)pLog);

		// 发送复位信号
		if (RunEsptoolCommand(pDlg, strCmd2, strOutput))
		{
			pLog = new CString(_T("\r\n>>> 复位成功！\r\n"));
			pDlg->PostMessage(WM_APPEND_LOG, LogType::Success, (LPARAM)pLog);
		}
		else
		{
			pLog = new CString(_T("\r\n>>> 复位失败！\r\n"));
			pDlg->PostMessage(WM_APPEND_LOG, LogType::Error, (LPARAM)pLog);
		}
	}
	else
	{
		pLog = new CString(_T("\r\n>>> 烧录失败！\r\n"));
		pDlg->PostMessage(WM_APPEND_LOG, LogType::Error, (LPARAM)pLog);
	}

	// 恢复按钮状态
	pDlg->PostMessage(WM_ENABLE_BURN_BUTTON, TRUE, 0);

	return 0;
}

// 辅助函数：将资源释放为文件
bool CEsp32FlashDownloadToolDlg::ExtractResourceToFile(int nID, LPCTSTR lpType, LPCTSTR lpFilePath)
{
	HRSRC hResource = FindResource(NULL, MAKEINTRESOURCE(nID), lpType);
	if (hResource == NULL)
		return false;

	HGLOBAL hGlobal = LoadResource(NULL, hResource);
	if (hGlobal == NULL)
		return false;

	DWORD dwSize = SizeofResource(NULL, hResource);
	LPVOID lpData = LockResource(hGlobal);
	if (lpData == NULL)
		return false;

	// 创建文件并写入
	HANDLE hFile = CreateFile(lpFilePath, GENERIC_WRITE, 0, NULL, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);
	if (hFile == INVALID_HANDLE_VALUE)
		return false;

	DWORD dwWritten;
	bool bSuccess = (WriteFile(hFile, lpData, dwSize, &dwWritten, NULL) && (dwWritten == dwSize));

	CloseHandle(hFile);
	FreeResource(hGlobal); // 释放加载的资源

	return bSuccess;
}

// 函数：获取串口列表并填充到 ComboBox
// 参数：pCombo - 指向 CComboBox 控件的指针
void CEsp32FlashDownloadToolDlg::FillComPortList(CComboBox* pCombo)
{
	if (pCombo == NULL) return;

	// 1. 清空现有的列表
	pCombo->ResetContent();

	// 2. 打开注册表键值
	// 路径：HARDWARE\DEVICEMAP\SERIALCOMM
	HKEY hKey;
	LONG lResult = RegOpenKeyEx(HKEY_LOCAL_MACHINE, _T("HARDWARE\\DEVICEMAP\\SERIALCOMM"), 0, KEY_READ, &hKey);

	// 如果打开失败（例如没有串口），直接返回
	if (lResult != ERROR_SUCCESS)
	{
		//pCombo->AddString(_T("未找到可用串口"));
		//pCombo->SetCurSel(0);
		return;
	}

	// 3. 遍历注册表中的值
	DWORD dwIndex = 0;
	TCHAR szValueName[256];
	TCHAR szPortName[256];
	DWORD dwValueNameLen = 256;
	DWORD dwPortNameLen = 256;
	DWORD dwType = REG_SZ;

	while (RegEnumValue(hKey, dwIndex, szValueName, &dwValueNameLen,
		NULL, &dwType, (LPBYTE)szPortName, &dwPortNameLen) == ERROR_SUCCESS)
	{
		// szPortName 就是串口名，例如 "COM1", "COM3"
		CString strPort = szPortName;

		// 4. 【关键逻辑】排除 COM1
		// 将字符串转为大写进行比较，防止 "com1" 漏网
		if (strPort.CompareNoCase(_T("COM1")) != 0)
		{
			// 如果不是 COM1，则加入下拉列表
			// 这里直接存字符串，如果需要存端口号，可以用 SetItemData
			pCombo->AddString(strPort);
		}

		// 重置长度变量，为下一次循环做准备
		dwValueNameLen = 256;
		dwPortNameLen = 256;
		dwIndex++;
	}

	// 5. 关闭注册表句柄
	RegCloseKey(hKey);

	// 6. 设置默认选中项
	if (pCombo->GetCount() > 0)
	{
		pCombo->SetCurSel(0); // 默认选中第一个
	}
	//else
	//{
	//	pCombo->AddString(_T("无可用串口"));
	//	pCombo->SetCurSel(0);
	//}
}

// 辅助函数：启用/禁用关键控件
// 参数：isEnable为TRUE表示启用/为FALSE表示禁用
void CEsp32FlashDownloadToolDlg::IsEnableKeyControls(BOOL isEnable)
{
	GetDlgItem(IDC_EDIT_FIRMWAREFOLDER)->EnableWindow(isEnable);
	m_ButtonSelectFirmware.EnableWindow(isEnable);
	m_ComboChipClass.EnableWindow(isEnable);
	m_ComboCommPort.EnableWindow(isEnable);
	GetDlgItem(IDC_BUTTON_BURNING)->EnableWindow(isEnable);
}

// 执行 esptool 命令并获取输出
// strCommand: 完整的命令行参数，例如 "write_flash 0x1000 firmware.bin"
// strOutput: 用于接收输出的 CString 引用
BOOL RunEsptoolCommand(CWnd* pDlg, const CString& strCommand, CString& strOutput)
{
	// 1. 准备启动信息
	STARTUPINFO si;
	PROCESS_INFORMATION pi;
	ZeroMemory(&si, sizeof(si));
	si.cb = sizeof(si);
	ZeroMemory(&pi, sizeof(pi));

	// 2. 设置安全属性，允许句柄继承
	SECURITY_ATTRIBUTES sa;
	sa.nLength = sizeof(SECURITY_ATTRIBUTES);
	sa.bInheritHandle = TRUE; // 关键：必须允许继承，子进程才能写入管道
	sa.lpSecurityDescriptor = NULL;

	HANDLE hReadPipe = NULL;
	HANDLE hWritePipe = NULL;

	// 3. 创建匿名管道
	if (!CreatePipe(&hReadPipe, &hWritePipe, &sa, 0))
	{
		AfxMessageBox(_T("创建管道失败"));
		return FALSE;
	}

	// 4. 配置标准输出重定向
	// 让子进程的 stdout 写入到管道的写入端
	si.hStdOutput = hWritePipe;
	si.hStdError = hWritePipe; // 通常也将 stderr 重定向到这里，以便捕获错误信息
	si.dwFlags = STARTF_USESTDHANDLES; // 关键：告诉 CreateProcess 使用 hStdOutput
	si.wShowWindow = SW_HIDE; // 隐藏子进程的黑窗口

	// 5. 构造完整命令行
	// 假设 esptool.exe 在当前目录下，或者你在资源释放时指定了绝对路径
	CString strExePath = _T("esptool.exe");
	CString strFullCmd;
	strFullCmd.Format(_T("%s %s"), strExePath, strCommand);
	CString* strMsg = new CString(strFullCmd + _T("\r\n\r\n"));

	pDlg->PostMessage(WM_APPEND_LOG, LogType::Info, (LPARAM)strMsg);

	// 注意：CreateProcess 的第二个参数可能会被修改，所以需要用非 const 的 buffer
	// 使用 LPTSTR 转换宏
	LPTSTR lpCmdLine = strFullCmd.GetBuffer();

	// 6. 启动进程
	// 使用 CREATE_NO_WINDOW 标志确保不弹出黑框
	BOOL bCreateSuccess = CreateProcess(
		NULL,                   // 应用程序名 (NULL 表示从命令行解析)
		lpCmdLine,              // 命令行参数
		NULL,                   // 进程安全属性
		NULL,                   // 线程安全属性
		TRUE,                   // 句柄继承 (必须为 TRUE 才能使用管道)
		CREATE_NO_WINDOW,       // 创建标志 (隐藏窗口)
		NULL,                   // 环境变量
		NULL,                   // 当前目录
		&si,                    // 启动信息
		&pi                     // 进程信息
	);

	strFullCmd.ReleaseBuffer();

	if (!bCreateSuccess)
	{
		AfxMessageBox(_T("启动 esptool 失败"));
		CloseHandle(hReadPipe);
		CloseHandle(hWritePipe);
		return FALSE;
	}

	// 7. 读取输出
	char szBuffer[4096];
	DWORD dwBytesRead;
	strOutput.Empty();

	// 关闭管道的写入端在父进程中，这很重要，否则子进程结束后 ReadFile 不会返回 FALSE
	CloseHandle(hWritePipe);
	hWritePipe = NULL; // 避免误用

	// 循环读取直到 ReadFile 返回 FALSE (表示管道写入端已关闭且无数据)
	while (true)
	{
		// 检查进程是否已结束，如果是，则退出循环
		if (WaitForSingleObject(pi.hProcess, 0) == WAIT_OBJECT_0)
		{
			// 进程已结束，跳出循环，准备读取剩余数据
			break;
		}

		// 使用 PeekNamedPipe 正确检测是否有数据
		DWORD dwAvail = 0;
		if (PeekNamedPipe(hReadPipe, NULL, 0, NULL, &dwAvail, NULL))
		{
			if (dwAvail > 0) // 确实有数据可读
			{
				if (ReadFile(hReadPipe, szBuffer, sizeof(szBuffer) - 1, &dwBytesRead, NULL) && dwBytesRead > 0)
				{
					szBuffer[dwBytesRead] = '\0';
					strOutput += szBuffer;

					CString* strMsg = new CString(szBuffer);
					LogType type = LogType::Info;
					if (strOutput.Find(_T("error")) != -1) type = LogType::Error;
					else if (strOutput.Find(_T("Warning")) != -1) type = LogType::Warning;
					pDlg->PostMessage(WM_APPEND_LOG, type, (LPARAM)strMsg);
				}
			}
			else
			{
				// 没有数据，短暂休眠以降低 CPU 占用
				Sleep(10);
			}
		}
		else
		{
			// PeekNamedPipe 失败，可能管道状态异常，尝试退出
			break;
		}
	}

	// 8. 读取进程结束后管道中剩余的数据
	// 注意：此时进程已结束，但管道中可能还有最后一批数据
	while (ReadFile(hReadPipe, szBuffer, sizeof(szBuffer) - 1, &dwBytesRead, NULL) && dwBytesRead > 0)
	{
		szBuffer[dwBytesRead] = '\0';
		strOutput += szBuffer;

		CString* strMsg = new CString(szBuffer);
		LogType type = LogType::Info;
		if (strOutput.Find(_T("error")) != -1) type = LogType::Error;
		else if (strOutput.Find(_T("Warning")) != -1) type = LogType::Warning;
		pDlg->PostMessage(WM_APPEND_LOG, type, (LPARAM)strMsg);
	}

	// 9. 清理句柄
	DWORD dwExitCode = 1; // 默认设为失败
	if (GetExitCodeProcess(pi.hProcess, &dwExitCode))
	{
		// 获取成功，dwExitCode 现在包含了 python 脚本的返回值
		// 注意：对于 esptool，通常 0 表示成功，非 0 表示失败
	}
	else
	{
		// 获取退出代码失败，视为异常
		dwExitCode = 1;
	}

	CloseHandle(hReadPipe);
	if (hWritePipe != NULL) CloseHandle(hWritePipe); // 关闭写入端，防止管道一直有数据
	CloseHandle(pi.hProcess);
	CloseHandle(pi.hThread);

	// 10. 根据退出代码返回 BOOL 值
	// 如果 dwExitCode 为 0，说明 esptool 执行成功，函数返回 TRUE；否则返回 FALSE
	return (dwExitCode == 0);
}

void CEsp32FlashDownloadToolDlg::SwitchPage(int nIndex)
{
	// 1. 确定目标页面指针
	//CDialogEx* pNewPage = NULL;
	//UINT nIDD = -1;
	//switch (nIndex)
	//{
	//case 0:
	//	pNewPage = &m_pagePython;
	//	nIDD = IDD_PROPPAGE_PYTHON;
	//	break;
	//case 1:
	//	pNewPage = &m_pageConda;
	//	nIDD = IDD_PROPPAGE_CONDA;
	//	break;
	//}

	//if (pNewPage == NULL) return;

	//// 2. 懒加载：如果页面还没创建，则创建它
	//if (pNewPage->GetSafeHwnd() == NULL)
	//{
	//	// Create 时父窗口传入 this (主对话框)，这样最稳定
	//	// 注意：确保 IDD 资源 ID 正确
	//	pNewPage->Create(nIDD, this);

	//	// 创建后，如果需要根据容器调整初始大小，可以在这里做一次
	//	// pNewPage->MoveWindow(&m_rectDisplayArea); 
	//}

	//// 3. 【关键修复】如果新页面就是当前页面，直接返回，避免重复操作导致闪烁
	//if (m_pCurrentPage == pNewPage)
	//{
	//	// 防止它被意外隐藏，强制显示一下（可选，视需求而定）
	//	// pNewPage->ShowWindow(SW_SHOW); 
	//	return;
	//}

	//// 4. 【关键修复】必须先隐藏旧页面！
	//// 你之前的代码注释掉了这一步，这是导致显示问题的核心原因
	//if (m_pCurrentPage != NULL && m_pCurrentPage->GetSafeHwnd() != NULL)
	//{
	//	m_pCurrentPage->ShowWindow(SW_HIDE);
	//}

	//// 5. 确保新页面的父窗口正确 (可选，通常 Create(this) 后不需要)
	//// 只有当你动态改变了父窗口才需要这个。
	//// 注意：不要在这里频繁调用 SetParent，可能会导致窗口句柄重建
	//if (pNewPage->GetParent() != this)
	//{
	//	pNewPage->SetParent(this);
	//}

	//// 6. 移动位置并显示
	//// 使用 SWP_NOZORDER 或者 &wndTop 都可以，关键是要有 SWP_SHOWWINDOW
	//pNewPage->SetWindowPos(&wndTop, m_rectDisplayArea.left - 2, m_rectDisplayArea.top, m_rectDisplayArea.Width(), m_rectDisplayArea.Height(), SWP_SHOWWINDOW);

	//// 7. 更新当前指针
	//m_pCurrentPage = pNewPage;
}
#pragma endregion 私有方法 end
