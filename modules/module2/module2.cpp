#include "module2.h"
#include <iostream>

MODULE2_VIEWER::MODULE2_VIEWER(wxWindow* aParent, KIWAY* aKiway)
    : KIWAY_PLAYER(aParent, aKiway, "Module 2 Viewer") {

    // 创建UI
    wxPanel* panel = new wxPanel(this);
    wxBoxSizer* sizer = new wxBoxSizer(wxVERTICAL);

    m_textCtrl = new wxTextCtrl(panel, wxID_ANY, "Module 2 Viewer Content",
        wxDefaultPosition, wxDefaultSize, wxTE_MULTILINE | wxTE_READONLY);
    sizer->Add(m_textCtrl, 1, wxEXPAND | wxALL, 5);

    wxBoxSizer* buttonSizer = new wxBoxSizer(wxHORIZONTAL);
    m_refreshButton = new wxButton(panel, wxID_ANY, "Refresh");
    m_clearButton = new wxButton(panel, wxID_ANY, "Clear");
    wxButton* exitButton = new wxButton(panel, wxID_EXIT, "Exit");

    buttonSizer->Add(m_refreshButton, 0, wxALL, 5);
    buttonSizer->Add(m_clearButton, 0, wxALL, 5);
    buttonSizer->Add(exitButton, 0, wxALL, 5);
    sizer->Add(buttonSizer, 0, wxALIGN_CENTER | wxALL, 5);

    panel->SetSizer(sizer);

    // 绑定事件
    Bind(wxEVT_BUTTON, &MODULE2_VIEWER::OnRefresh, this, m_refreshButton->GetId());
    Bind(wxEVT_BUTTON, &MODULE2_VIEWER::OnClear, this, m_clearButton->GetId());
    Bind(wxEVT_BUTTON, &MODULE2_VIEWER::OnExit, this, wxID_EXIT);

    SetSize(400, 300);
    Centre();
}

MODULE2_VIEWER::~MODULE2_VIEWER() {}

void MODULE2_VIEWER::KiwayMailIn(KIWAY_EXPRESS& aEvent) {
    std::cout << "Module2 received message: " << static_cast<int>(aEvent.Command()) << std::endl;
    std::cout << "Payload: " << aEvent.Payload() << std::endl;

    switch (aEvent.Command()) {
    case MAIL_T::MAIL_LOAD_DATA:
        UpdateView(aEvent.Payload());
        break;
    case MAIL_T::MAIL_UPDATE_VIEW:
        UpdateView(aEvent.Payload());
        break;
    case MAIL_T::MAIL_MODULE2_SPECIFIC:
        UpdateView("Module2 specific: " + aEvent.Payload());
        break;
    default:
        std::cout << "Unknown command type" << std::endl;
    }
}

void MODULE2_VIEWER::UpdateView(const std::string& data) {
    m_textCtrl->SetValue(data);
    std::cout << "Module2 updated view: " << data << std::endl;
}

void MODULE2_VIEWER::ClearView() {
    m_textCtrl->Clear();
    std::cout << "Module2 cleared view" << std::endl;
}

void MODULE2_VIEWER::OnRefresh(wxCommandEvent& event) {
    UpdateView("Refreshed at " + wxDateTime::Now().Format("%H:%M:%S").ToStdString());
}

void MODULE2_VIEWER::OnClear(wxCommandEvent& event) {
    ClearView();
}

void MODULE2_VIEWER::OnExit(wxCommandEvent& event) {
    Close(true);
}

// KIFACE实现
bool MODULE2_IFACE::OnKifaceStart(void* aProgram, int aCtlBits, KIWAY* aKiway) {
    std::cout << "Module2 starting..." << std::endl;
    return true;
}

void MODULE2_IFACE::OnKifaceEnd() {
    std::cout << "Module2 ending..." << std::endl;
}

wxWindow* MODULE2_IFACE::CreateKiWindow(wxWindow* aParent, int aClassId,
    KIWAY* aKiway, int aCtlBits) {
    return new MODULE2_VIEWER(aParent, aKiway);
}

// DLL导出函数
extern "C" {
    KIFACE* KIFACE_1(int* aKIFACEversion, int aKIWAYversion, void* aProgram) {
        *aKIFACEversion = KIFACE_VERSION;

        if (aKIWAYversion != KIFACE_VERSION) {
            return nullptr;
        }

        static MODULE2_IFACE iface;
        return &iface;
    }
}