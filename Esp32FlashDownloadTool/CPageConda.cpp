// CPageConda.cpp: 实现文件
//

#include "pch.h"
#include "Esp32FlashDownloadTool.h"
#include "afxdialogex.h"
#include "CPageConda.h"


// CPageConda 对话框

IMPLEMENT_DYNAMIC(CPageConda, CDialogEx)

CPageConda::CPageConda(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_PROPPAGE_CONDA, pParent)
    , m_strCondaPath(_T(""))
{

}

CPageConda::~CPageConda()
{
}

void CPageConda::DoDataExchange(CDataExchange* pDX)
{
    CDialogEx::DoDataExchange(pDX);
    DDX_Text(pDX, IDC_EDIT_CONDAPATH, m_strCondaPath);
}


BEGIN_MESSAGE_MAP(CPageConda, CDialogEx)
	ON_BN_CLICKED(IDC_BUTTON_OPENCONDAEXE, &CPageConda::OnBnClickedButtonOpencondaexe)
END_MESSAGE_MAP()


// CPageConda 消息处理程序

BOOL CPageConda::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// TODO:  在此添加额外的初始化

	return TRUE;  // return TRUE unless you set the focus to a control
	// 异常: OCX 属性页应返回 FALSE
}

#pragma region    事件响应 start
// 打开conda.exe
void CPageConda::OnBnClickedButtonOpencondaexe()
{
	// TODO: 在此添加控件通知处理程序代码
    CFileDialog dlg(TRUE, _T("exe"), _T("conda.exe"), OFN_FILEMUSTEXIST | OFN_HIDEREADONLY, _T("Conda Executable|conda.exe|All Files|*.*||"), this, 0, FALSE);
    dlg.m_ofn.lpstrTitle = _T("选择Conda可执行程序");

    if (dlg.DoModal() == IDOK)
    {
        m_strCondaPath = dlg.GetPathName();
        UpdateData(FALSE);
    }
}
#pragma endregion 事件响应 end