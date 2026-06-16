#include "stdafx.h"
#include "PngDialog.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif

BEGIN_MESSAGE_MAP(CPngStatic, CStatic)
    ON_WM_PAINT()
END_MESSAGE_MAP()

BOOL CPngStatic::LoadPng(LPCTSTR path)
{
    m_img.Destroy();
    HRESULT hr = m_img.Load(path);
    Invalidate();
    return SUCCEEDED(hr);
}

void CPngStatic::OnPaint()
{
    CPaintDC dc(this);
    CRect rc;
    GetClientRect(&rc);
    dc.FillSolidRect(rc, RGB(245, 248, 252));
    if (!m_img.IsNull())
        m_img.Draw(dc.m_hDC, rc);
}

CPngButton::CPngButton() : m_tracking(FALSE), m_hovering(FALSE) {}

BEGIN_MESSAGE_MAP(CPngButton, CButton)
    ON_WM_MOUSEMOVE()
    ON_MESSAGE(WM_MOUSELEAVE, OnMouseLeave)
END_MESSAGE_MAP()

BOOL CPngButton::LoadPng(LPCTSTR normalPath)
{
    m_img.Destroy();
    if (FAILED(m_img.Load(normalPath)))
        return FALSE;
    ModifyStyle(0, BS_OWNERDRAW);
    Invalidate();
    return TRUE;
}

void CPngButton::DrawItem(LPDRAWITEMSTRUCT ds)
{
    CDC* dc = CDC::FromHandle(ds->hDC);
    CRect rc = ds->rcItem;
    dc->FillSolidRect(rc, RGB(245, 248, 252));
    if (!m_img.IsNull())
        m_img.Draw(ds->hDC, rc);
    if (ds->itemState & ODS_FOCUS)
        dc->DrawFocusRect(rc);
}

void CPngButton::OnMouseMove(UINT nFlags, CPoint point)
{
    if (!m_tracking)
    {
        TRACKMOUSEEVENT tme;
        ZeroMemory(&tme, sizeof(tme));
        tme.cbSize = sizeof(tme);
        tme.dwFlags = TME_LEAVE;
        tme.hwndTrack = m_hWnd;
        TrackMouseEvent(&tme);
        m_tracking = TRUE;
    }
    if (!m_hovering)
    {
        m_hovering = TRUE;
        Invalidate();
    }
    CButton::OnMouseMove(nFlags, point);
}

LRESULT CPngButton::OnMouseLeave(WPARAM, LPARAM)
{
    m_tracking = FALSE;
    m_hovering = FALSE;
    Invalidate();
    return 0;
}

BEGIN_MESSAGE_MAP(CPngDialog, CDialogEx)
    ON_WM_SIZE()
    ON_BN_CLICKED(IDC_BTN_SAVE, OnSaveClicked)
    ON_BN_CLICKED(IDC_BTN_CLOSE, OnCloseClicked)
END_MESSAGE_MAP()

CPngDialog::CPngDialog(CWnd* pParent) : CDialogEx(CPngDialog::IDD, pParent) {}

void CPngDialog::DoDataExchange(CDataExchange* pDX)
{
    CDialogEx::DoDataExchange(pDX);
}

BOOL CPngDialog::OnInitDialog()
{
    CDialogEx::OnInitDialog();
    SetWindowText(_T("User Information"));
    ModifyStyle(0, WS_THICKFRAME | WS_MAXIMIZEBOX | WS_MINIMIZEBOX);

    CreateInterface();
    LoadImages();
    FillDefaultData();

    CRect rc;
    GetClientRect(&rc);
    m_initialDialogSize = CSize(rc.Width(), rc.Height());
    SaveInitialLayout();
    return TRUE;
}

void CPngDialog::SetControlFont(CWnd& wnd)
{
    wnd.SetFont(GetFont());
}

void CPngDialog::CreateInterface()
{
    m_header.Create(_T(""), WS_CHILD | WS_VISIBLE | SS_OWNERDRAW, CRect(0, 0, 720, 120), this, IDC_HEADER_IMAGE);

    m_groupPersonal.Create(_T("Personal Information"), WS_CHILD | WS_VISIBLE | BS_GROUPBOX, CRect(18, 145, 370, 455), this, IDC_GROUP_PERSONAL);
    m_groupPrefs.Create(_T("Preferences"), WS_CHILD | WS_VISIBLE | BS_GROUPBOX, CRect(390, 145, 700, 245), this, IDC_GROUP_PREFS);
    m_groupGender.Create(_T("Gender"), WS_CHILD | WS_VISIBLE | BS_GROUPBOX, CRect(390, 265, 700, 340), this, IDC_GROUP_GENDER);
    m_groupAccount.Create(_T("Account Type"), WS_CHILD | WS_VISIBLE | BS_GROUPBOX, CRect(390, 360, 700, 455), this, IDC_GROUP_ACCOUNT);

    m_lblName.Create(_T("Full Name:"), WS_CHILD | WS_VISIBLE, CRect(35, 178, 125, 198), this, IDC_LABEL_NAME);
    m_editName.Create(WS_CHILD | WS_VISIBLE | WS_BORDER | ES_AUTOHSCROLL, CRect(130, 173, 340, 200), this, IDC_EDIT_NAME);

    m_lblEmail.Create(_T("Email:"), WS_CHILD | WS_VISIBLE, CRect(35, 222, 125, 242), this, IDC_LABEL_EMAIL);
    m_editEmail.Create(WS_CHILD | WS_VISIBLE | WS_BORDER | ES_AUTOHSCROLL, CRect(130, 217, 340, 244), this, IDC_EDIT_EMAIL);

    m_lblPhone.Create(_T("Phone:"), WS_CHILD | WS_VISIBLE, CRect(35, 266, 125, 286), this, IDC_LABEL_PHONE);
    m_editPhone.Create(WS_CHILD | WS_VISIBLE | WS_BORDER | ES_AUTOHSCROLL, CRect(130, 261, 340, 288), this, IDC_EDIT_PHONE);

    m_lblCountry.Create(_T("Country:"), WS_CHILD | WS_VISIBLE, CRect(35, 310, 125, 330), this, IDC_LABEL_COUNTRY);
    m_comboCountry.Create(WS_CHILD | WS_VISIBLE | WS_BORDER | CBS_DROPDOWNLIST, CRect(130, 305, 340, 332), this, IDC_COMBO_COUNTRY);

    m_lblAddress.Create(_T("Address:"), WS_CHILD | WS_VISIBLE, CRect(35, 355, 125, 375), this, IDC_LABEL_ADDRESS);
    m_editAddress.Create(WS_CHILD | WS_VISIBLE | WS_BORDER | ES_MULTILINE | ES_AUTOVSCROLL | WS_VSCROLL, CRect(130, 350, 340, 430), this, IDC_EDIT_ADDRESS);

    m_checkNews.Create(_T("Subscribe to newsletter"), WS_CHILD | WS_VISIBLE | BS_AUTOCHECKBOX, CRect(410, 177, 610, 202), this, IDC_CHECK_NEWS);
    m_checkNotify.Create(_T("Enable notifications"), WS_CHILD | WS_VISIBLE | BS_AUTOCHECKBOX, CRect(410, 212, 610, 237), this, IDC_CHECK_NOTIFY);

    m_radioMale.Create(_T("Male"), WS_CHILD | WS_VISIBLE | BS_AUTORADIOBUTTON | WS_GROUP, CRect(410, 297, 480, 322), this, IDC_RADIO_MALE);
    m_radioFemale.Create(_T("Female"), WS_CHILD | WS_VISIBLE | BS_AUTORADIOBUTTON, CRect(500, 297, 585, 322), this, IDC_RADIO_FEMALE);
    m_radioOther.Create(_T("Other"), WS_CHILD | WS_VISIBLE | BS_AUTORADIOBUTTON, CRect(605, 297, 680, 322), this, IDC_RADIO_OTHER);

    m_lblLevel.Create(_T("Account Level:"), WS_CHILD | WS_VISIBLE, CRect(410, 397, 510, 417), this, IDC_LABEL_LEVEL);
    m_comboLevel.Create(WS_CHILD | WS_VISIBLE | WS_BORDER | CBS_DROPDOWNLIST, CRect(515, 392, 670, 420), this, IDC_COMBO_LEVEL);

    m_btnSave.Create(_T(""), WS_CHILD | WS_VISIBLE | BS_OWNERDRAW, CRect(440, 488, 555, 530), this, IDC_BTN_SAVE);
    m_btnClose.Create(_T(""), WS_CHILD | WS_VISIBLE | BS_OWNERDRAW, CRect(575, 488, 690, 530), this, IDC_BTN_CLOSE);

    CWnd* controls[] = { &m_groupPersonal,&m_groupPrefs,&m_groupGender,&m_groupAccount,&m_lblName,&m_lblEmail,&m_lblPhone,&m_lblCountry,&m_lblAddress,&m_lblLevel,&m_editName,&m_editEmail,&m_editPhone,&m_comboCountry,&m_editAddress,&m_checkNews,&m_checkNotify,&m_radioMale,&m_radioFemale,&m_radioOther,&m_comboLevel };
    for (int i = 0; i < sizeof(controls) / sizeof(controls[0]); ++i)
        controls[i]->SetFont(GetFont());
}

void CPngDialog::LoadImages()
{
    // The project copies this res folder beside the EXE after build.
    // It also works from the project folder during Debug because res is included there.
    if (!m_header.LoadPng(_T("res\header.png")))
        m_header.LoadPng(_T("..\MFC_PNG_Dialog\res\header.png"));

    if (!m_btnSave.LoadPng(_T("res\btn_save.png")))
        m_btnSave.LoadPng(_T("..\MFC_PNG_Dialog\res\btn_save.png"));

    if (!m_btnClose.LoadPng(_T("res\btn_close.png")))
        m_btnClose.LoadPng(_T("..\MFC_PNG_Dialog\res\btn_close.png"));
}

void CPngDialog::FillDefaultData()
{
    m_editName.SetWindowText(_T("John Doe"));
    m_editEmail.SetWindowText(_T("john.doe@example.com"));
    m_editPhone.SetWindowText(_T("+1 (555) 123-4567"));
    m_editAddress.SetWindowText(_T("123 Main Street,
New York, NY 10001"));

    m_comboCountry.AddString(_T("United States"));
    m_comboCountry.AddString(_T("Canada"));
    m_comboCountry.AddString(_T("United Kingdom"));
    m_comboCountry.SetCurSel(0);

    m_comboLevel.AddString(_T("Standard User"));
    m_comboLevel.AddString(_T("Administrator"));
    m_comboLevel.AddString(_T("Guest"));
    m_comboLevel.SetCurSel(0);

    m_checkNews.SetCheck(BST_CHECKED);
    CheckRadioButton(IDC_RADIO_MALE, IDC_RADIO_OTHER, IDC_RADIO_MALE);
}

void CPngDialog::SaveInitialLayout()
{
    UINT ids[] = {
        IDC_HEADER_IMAGE, IDC_GROUP_PERSONAL, IDC_GROUP_PREFS, IDC_GROUP_GENDER, IDC_GROUP_ACCOUNT,
        IDC_LABEL_NAME, IDC_EDIT_NAME, IDC_LABEL_EMAIL, IDC_EDIT_EMAIL, IDC_LABEL_PHONE, IDC_EDIT_PHONE,
        IDC_LABEL_COUNTRY, IDC_COMBO_COUNTRY, IDC_LABEL_ADDRESS, IDC_EDIT_ADDRESS,
        IDC_CHECK_NEWS, IDC_CHECK_NOTIFY, IDC_RADIO_MALE, IDC_RADIO_FEMALE, IDC_RADIO_OTHER,
        IDC_LABEL_LEVEL, IDC_COMBO_LEVEL, IDC_BTN_SAVE, IDC_BTN_CLOSE
    };
    m_layout.clear();
    for (int i = 0; i < sizeof(ids) / sizeof(ids[0]); ++i)
    {
        CWnd* wnd = GetDlgItem(ids[i]);
        if (!wnd) continue;
        CRect r;
        wnd->GetWindowRect(&r);
        ScreenToClient(&r);
        LayoutItem item;
        item.id = ids[i];
        item.rect = r;
        m_layout.push_back(item);
    }
}

void CPngDialog::ResizeControls()
{
    if (m_initialDialogSize.cx <= 0 || m_initialDialogSize.cy <= 0)
        return;
    CRect rc;
    GetClientRect(&rc);
    double sx = (double)rc.Width() / (double)m_initialDialogSize.cx;
    double sy = (double)rc.Height() / (double)m_initialDialogSize.cy;

    for (size_t i = 0; i < m_layout.size(); ++i)
    {
        CRect r = m_layout[i].rect;
        r.left = (LONG)(r.left * sx);
        r.top = (LONG)(r.top * sy);
        r.right = (LONG)(r.right * sx);
        r.bottom = (LONG)(r.bottom * sy);
        CWnd* wnd = GetDlgItem(m_layout[i].id);
        if (wnd)
            wnd->MoveWindow(r, TRUE);
    }
}

void CPngDialog::OnSize(UINT nType, int cx, int cy)
{
    CDialogEx::OnSize(nType, cx, cy);
    if (::IsWindow(m_header.m_hWnd))
        ResizeControls();
}

void CPngDialog::OnSaveClicked()
{
    CString name, email, country, level;
    m_editName.GetWindowText(name);
    m_editEmail.GetWindowText(email);
    int countryIndex = m_comboCountry.GetCurSel();
    if (countryIndex >= 0) m_comboCountry.GetLBText(countryIndex, country);
    int levelIndex = m_comboLevel.GetCurSel();
    if (levelIndex >= 0) m_comboLevel.GetLBText(levelIndex, level);

    CString msg;
    msg.Format(_T("Saved successfully.

Name: %s
Email: %s
Country: %s
Account: %s"), name, email, country, level);
    AfxMessageBox(msg);
}

void CPngDialog::OnCloseClicked()
{
    EndDialog(IDCANCEL);
}
