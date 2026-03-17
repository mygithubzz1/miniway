#include "module1.h"
#include <iostream>

MODULE1_EDITOR::MODULE1_EDITOR(wxWindow* aParent, KIWAY* aKiway)
    : KIWAY_PLAYER(aParent, aKiway, "Module 1 Editor") {

    // 创建UI
    wxPanel* panel = new wxPanel(this);
    wxBoxSizer* sizer = new wxBoxSizer(wxVERTICAL);

    m_textCtrl = new wxTextCtrl(panel, wxID_ANY, "Module 1 Content",
        wxDefaultPosition, wxDefaultSize, wxTE_MULTILINE);
    sizer->Add(m_textCtrl, 1, wxEXPAND | wxALL, 5);

    wxBoxSizer* buttonSizer = new wxBoxSizer(wxHORIZONTAL);
    m_saveButton = new wxButton(panel, wxID_ANY, "Save");
    wxButton* exitButton = new wxButton(panel, wxID_EXIT, "Exit");

    buttonSizer->Add(m_saveButton, 0, wxALL, 5);
    buttonSizer->Add(exitButton, 0, wxALL, 5);
    sizer->Add(buttonSizer, 0, wxALIGN_CENTER | wxALL, 5);

    panel->SetSizer(sizer);

    // 绑定事件
    Bind(wxEVT_BUTTON, &MODULE1_EDITOR::OnSave, this, m_saveButton->GetId());
    Bind(wxEVT_BUTTON, &MODULE1_EDITOR::OnExit, this, wxID_EXIT);

    SetSize(400, 300);
    Centre();
}

MODULE1_EDITOR::~MODULE1_EDITOR() {}

void MODULE1_EDITOR::KiwayMailIn(KIWAY_EXPRESS& aEvent) {
    std::cout << "Module1 received message: " << static_cast<int>(aEvent.Command()) << std::endl;
    std::cout << "Payload: " << aEvent.Payload() << std::endl;

    switch (aEvent.Command()) {
    case MAIL_T::MAIL_LOAD_DATA:
        LoadData(aEvent.Payload());
        break;
    case MAIL_T::MAIL_SAVE_DATA:
        SaveData();
        break;
    case MAIL_T::MAIL_UPDATE_VIEW:
        m_textCtrl->SetValue(aEvent.Payload());
        break;
    default:
        std::cout << "Unknown command type" << std::endl;
    }
}

void MODULE1_EDITOR::LoadData(const std::string& data) {
    m_textCtrl->SetValue(data);
    std::cout << "Module1 loaded data: " << data << std::endl;
}

void MODULE1_EDITOR::SaveData() {
    std::string data = m_textCtrl->GetValue().ToStdString();
    std::cout << "Module1 saving data: " << data << std::endl;
    wxMessageBox("Data saved successfully!", "Module 1", wxOK, this);
}

void MODULE1_EDITOR::OnSave(wxCommandEvent& event) {
    SaveData();
}

void MODULE1_EDITOR::OnExit(wxCommandEvent& event) {
    Close(true);
}

// KIFACE实现
bool MODULE1_IFACE::OnKifaceStart(void* aProgram, int aCtlBits, KIWAY* aKiway) {
    std::cout << "Module1 starting..." << std::endl;
    return true;
}

void MODULE1_IFACE::OnKifaceEnd() {
    std::cout << "Module1 ending..." << std::endl;
}

wxWindow* MODULE1_IFACE::CreateKiWindow(wxWindow* aParent, int aClassId,
    KIWAY* aKiway, int aCtlBits) {
    return new MODULE1_EDITOR(aParent, aKiway);
}

// DLL导出函数
extern "C" {
    KIFACE* KIFACE_1(int* aKIFACEversion, int aKIWAYversion, void* aProgram) {
        *aKIFACEversion = KIFACE_VERSION;

        if (aKIWAYversion != KIFACE_VERSION) {
            return nullptr;
        }

        static MODULE1_IFACE iface;
        return &iface;
    }
}