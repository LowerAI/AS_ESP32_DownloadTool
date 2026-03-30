// CPagePython.cpp: 实现文件
//

#include "pch.h"
#include "Esp32FlashDownloadTool.h"
#include "afxdialogex.h"
#include "CPagePython.h"


// CPagePython 对话框

IMPLEMENT_DYNAMIC(CPagePython, CDialogEx)

CPagePython::CPagePython(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_PROPPAGE_PYTHON, pParent)
	, m_strPythonPath(_T(""))
{

}

CPagePython::~CPagePython()
{
}

void CPagePython::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_CBString(pDX, IDC_COMBO_PYTHONPATH, m_strPythonPath);
}


BEGIN_MESSAGE_MAP(CPagePython, CDialogEx)
    ON_BN_CLICKED(IDC_BUTTON_OPENPYTHONEXE, &CPagePython::OnBnClickedButtonOpenpythonexe)
END_MESSAGE_MAP()


// CPagePython 消息处理程序

BOOL CPagePython::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// TODO:  在此添加额外的初始化
    InitData();

	return TRUE;  // return TRUE unless you set the focus to a control
	// 异常: OCX 属性页应返回 FALSE
}

#pragma region    事件响应 start
// 打开python.exe
void CPagePython::OnBnClickedButtonOpenpythonexe()
{
    // TODO: 在此添加控件通知处理程序代码
    CFileDialog dlg(TRUE, _T("exe"), _T("python.exe"), OFN_FILEMUSTEXIST | OFN_HIDEREADONLY, _T("Python Executable|python.exe|All Files|*.*||"), this, 0, FALSE);
    dlg.m_ofn.lpstrTitle = _T("选择Python可执行程序");

    if (dlg.DoModal() == IDOK)
    {
        CString strPath = dlg.GetPathName();

        // 更新 Combo Box
        CComboBox* pCombo = (CComboBox*)GetDlgItem(IDC_COMBO_PYTHONPATH);
        if (pCombo)
        {
            // 检查是否已存在，避免重复添加
            int nFind = pCombo->FindStringExact(-1, strPath);
            if (nFind == CB_ERR)
            {
                pCombo->AddString(strPath);
                pCombo->SetCurSel(pCombo->GetCount() - 1); // 选中最后一项
            }
            else
            {
                pCombo->SetCurSel(nFind);
            }
        }

        m_strPythonPath = strPath;
    }
}
#pragma endregion 事件响应 end

#pragma region    私有方法 start
void CPagePython::InitData()
{
    // 1. 初始化 Combo Box 控件
    // 获取控件指针 (或者直接用 m_strPythonPath 变量也可以，但用指针更灵活)
    CComboBox* pCombo = (CComboBox*)GetDlgItem(IDC_COMBO_PYTHONPATH);
    if (pCombo != NULL)
    {
        // 2. 调用查找函数
        CString strFoundPath;
        if (FindPythonExe(strFoundPath))
        {
            // 3. 将路径加入下拉列表
            int nIndex = pCombo->AddString(strFoundPath);
            if (nIndex != CB_ERR)
            {
                // 4. 设置选中该项
                pCombo->SetCurSel(nIndex);

                // 5. 同步变量 (可选，如果你需要在 OnOK 中获取值)
                m_strPythonPath = strFoundPath;
            }
        }
        else
        {
            // 没找到时的处理：可以加一个提示文本，或者留空
            //pCombo->AddString(_T("未找到 Python 环境，请手动浏览..."));
            pCombo->SetCurSel(0);
        }
    }
}

// 辅助函数：判断路径是否为 Windows Store 的“假”别名
bool IsWindowsAppsAlias(const CString& strPath)
{
    // 1. 简单字符串匹配：如果路径中包含 "WindowsApps"，极大概率是别名
    if (strPath.Find(_T("WindowsApps")) != -1)
    {
        return true;
    }
    return false;
}

/// <summary>
/// 查找python.exe
/// </summary>
/// <param name="strPath"></param>
/// <returns></returns>
BOOL CPagePython::FindPythonExe(CString& strPath)
{
    // 1. 获取 PATH 环境变量
    DWORD nSize = GetEnvironmentVariable(_T("PATH"), NULL, 0);
    if (nSize == 0) return FALSE;

    TCHAR* szPathEnv = new TCHAR[nSize];
    GetEnvironmentVariable(_T("PATH"), szPathEnv, nSize);

    CString strPathVar(szPathEnv);
    delete[] szPathEnv;

    // 2. 遍历 PATH 中的每一个目录
    int nPos = 0;
    CString strToken;

    // 用于记录找到的第一个“可用”路径（以防万一，也可以只找第一个）
    // 这里我们采用“找到第一个真身就返回”的策略
    while ((strToken = strPathVar.Tokenize(_T(";"), nPos)) != _T(""))
    {
        strToken.Trim();
        if (strToken.IsEmpty()) continue;

        // --- 关键点 A: 排除 WindowsApps 目录 ---
        // 如果路径里包含 WindowsApps，直接跳过，不要检查它
        if (IsWindowsAppsAlias(strToken))
        {
            continue;
        }

        // 3. 拼接 python.exe 路径
        CString strFullPath;
        if (strToken.Right(1) != _T("\\"))
            strFullPath = strToken + _T("\\python.exe");
        else
            strFullPath = strToken + _T("python.exe");

        // --- 关键点 B: 验证文件真实存在且是普通文件 ---
        // GetFileAttributes 返回 -1 (0xFFFFFFFF) 表示文件不存在
        DWORD dwAttrs = GetFileAttributes(strFullPath);

        if (dwAttrs != INVALID_FILE_ATTRIBUTES)
        {
            // 进一步检查：确保它不是目录，且最好不是快捷方式(.lnk)
            // 虽然 python.exe 本身不是 .lnk，但 WindowsApps 下的别名有时会被识别为特殊文件
            if (!(dwAttrs & FILE_ATTRIBUTE_DIRECTORY))
            {
                // 找到了！
                // 为了双重保险，你可以尝试运行 "python.exe --version" 来验证
                // 但通常排除 WindowsApps 后，剩下的就是真货了
                strPath = strFullPath;
                return TRUE;
            }
        }
    }

    return FALSE; // 遍历完都没找到真正的 python.exe
}
#pragma endregion 私有方法 end
