#include "stdafx.h"
#include "PngDialogApp.h"
#include "PngDialog.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif

BEGIN_MESSAGE_MAP(CPngDialogApp, CWinApp)
END_MESSAGE_MAP()

CPngDialogApp theApp;

BOOL CPngDialogApp::InitInstance()
{
    INITCOMMONCONTROLSEX InitCtrls;
    InitCtrls.dwSize = sizeof(InitCtrls);
    InitCtrls.dwICC = ICC_WIN95_CLASSES;
    InitCommonControlsEx(&InitCtrls);

    CWinApp::InitInstance();
    AfxEnableControlContainer();

    CPngDialog dlg;
    m_pMainWnd = &dlg;
    dlg.DoModal();
    return FALSE;
}
