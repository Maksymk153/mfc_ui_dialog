#pragma once
#include "stdafx.h"
#include "resource.h"

class CPngStatic : public CStatic
{
public:
    BOOL LoadPng(LPCTSTR path);
protected:
    CImage m_img;
    afx_msg void OnPaint();
    DECLARE_MESSAGE_MAP()
};

class CPngButton : public CButton
{
public:
    CPngButton();
    BOOL LoadPng(LPCTSTR normalPath);
protected:
    CImage m_img;
    BOOL m_tracking;
    BOOL m_hovering;
    afx_msg void DrawItem(LPDRAWITEMSTRUCT lpDrawItemStruct);
    afx_msg void OnMouseMove(UINT nFlags, CPoint point);
    afx_msg LRESULT OnMouseLeave(WPARAM, LPARAM);
    DECLARE_MESSAGE_MAP()
};

class CPngDialog : public CDialogEx
{
public:
    CPngDialog(CWnd* pParent = NULL);
    enum { IDD = IDD_PNG_DIALOG };

protected:
    virtual BOOL OnInitDialog();
    virtual void DoDataExchange(CDataExchange* pDX);

    CPngStatic m_header;
    CButton m_groupPersonal, m_groupPrefs, m_groupGender, m_groupAccount;
    CStatic m_lblName, m_lblEmail, m_lblPhone, m_lblCountry, m_lblAddress, m_lblLevel;
    CEdit m_editName, m_editEmail, m_editPhone, m_editAddress;
    CComboBox m_comboCountry, m_comboLevel;
    CButton m_checkNews, m_checkNotify, m_radioMale, m_radioFemale, m_radioOther;
    CPngButton m_btnSave, m_btnClose;

    CSize m_initialDialogSize;
    struct LayoutItem { UINT id; CRect rect; };
    std::vector<LayoutItem> m_layout;

    void CreateInterface();
    void LoadImages();
    void FillDefaultData();
    void SaveInitialLayout();
    void ResizeControls();
    void SetControlFont(CWnd& wnd);

    afx_msg void OnSize(UINT nType, int cx, int cy);
    afx_msg void OnSaveClicked();
    afx_msg void OnCloseClicked();
    DECLARE_MESSAGE_MAP()
};
