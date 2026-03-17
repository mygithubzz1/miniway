#include <wx/wx.h>
#include "kiway.h"
#include "kiway_player.h"
#include "kiway_express.h"
#include <iostream>

// 主应用程序类
class MyApp : public wxApp {
public:
    virtual bool OnInit() override;
    virtual int OnExit() override;

private:
    KIWAY* m_kiway;
};

// 主窗口类
class MainWindow : public wxFrame {
public:
    MainWindow(KIWAY* kiway);

private:
    KIWAY* m_kiway;
    KIWAY_PLAYER* m_module1Editor;
    KIWAY_PLAYER* m_module2Viewer;

    void OnModule1(wxCommandEvent& event);
    void OnModule2(wxCommandEvent& event);
    void OnSendToModule1(wxCommandEvent& event);
    void OnSendToModule2(wxCommandEvent& event);
    void OnExit(wxCommandEvent& event);
    void OnModule1Closed(wxCloseEvent& event);
    void OnModule1Destroyed(wxWindowDestroyEvent& event);
    void OnModule2Closed(wxCloseEvent& event);
    void OnModule2Destroyed(wxWindowDestroyEvent& event);

    wxTextCtrl* m_messageText;
};

bool MyApp::OnInit() {
    std::cout << "=== Mini KIWAY Architecture Demo ===" << std::endl;
    std::cout << "====================================" << std::endl;

    // 创建 KIWAY 实例
    m_kiway = new KIWAY(0);

    // 创建主窗口
    MainWindow* mainWindow = new MainWindow(m_kiway);
    mainWindow->Show(true);

    return true;
}

int MyApp::OnExit() {
    // 清理 KIWAY
    delete m_kiway;

    std::cout << "Application exiting..." << std::endl;
    return wxApp::OnExit();
}

MainWindow::MainWindow(KIWAY* kiway)
    : wxFrame(nullptr, wxID_ANY, "Mini KIWAY Architecture Demo"),
    m_kiway(kiway), m_module1Editor(nullptr), m_module2Viewer(nullptr) {

    // 创建UI
    wxPanel* panel = new wxPanel(this);
    wxBoxSizer* mainSizer = new wxBoxSizer(wxVERTICAL);

    // 按钮区域
    wxBoxSizer* buttonSizer = new wxBoxSizer(wxHORIZONTAL);

    wxButton* module1Btn = new wxButton(panel, wxID_ANY, "Open Module 1");
    wxButton* module2Btn = new wxButton(panel, wxID_ANY, "Open Module 2");
    wxButton* sendTo1Btn = new wxButton(panel, wxID_ANY, "Send to Module 1");
    wxButton* sendTo2Btn = new wxButton(panel, wxID_ANY, "Send to Module 2");
    wxButton* exitBtn = new wxButton(panel, wxID_EXIT, "Exit");

    buttonSizer->Add(module1Btn, 0, wxALL, 5);
    buttonSizer->Add(module2Btn, 0, wxALL, 5);
    buttonSizer->Add(sendTo1Btn, 0, wxALL, 5);
    buttonSizer->Add(sendTo2Btn, 0, wxALL, 5);
    buttonSizer->Add(exitBtn, 0, wxALL, 5);

    // 消息输入区域
    wxBoxSizer* messageSizer = new wxBoxSizer(wxHORIZONTAL);
    wxStaticText* label = new wxStaticText(panel, wxID_ANY, "Message:");
    m_messageText = new wxTextCtrl(panel, wxID_ANY, "Hello from main!");

    messageSizer->Add(label, 0, wxALL | wxALIGN_CENTER_VERTICAL, 5);
    messageSizer->Add(m_messageText, 1, wxALL | wxEXPAND, 5);

    // 状态显示
    wxTextCtrl* statusText = new wxTextCtrl(panel, wxID_ANY,
        "Welcome to Mini KIWAY Architecture Demo!\n"
        "Click buttons to test module loading and communication.",
        wxDefaultPosition, wxDefaultSize,
        wxTE_MULTILINE | wxTE_READONLY);

    mainSizer->Add(buttonSizer, 0, wxALIGN_CENTER | wxALL, 10);
    mainSizer->Add(messageSizer, 0, wxEXPAND | wxALL, 10);
    mainSizer->Add(statusText, 1, wxEXPAND | wxALL, 10);

    panel->SetSizer(mainSizer);

    // 绑定事件
    Bind(wxEVT_BUTTON, &MainWindow::OnModule1, this, module1Btn->GetId());
    Bind(wxEVT_BUTTON, &MainWindow::OnModule2, this, module2Btn->GetId());
    Bind(wxEVT_BUTTON, &MainWindow::OnSendToModule1, this, sendTo1Btn->GetId());
    Bind(wxEVT_BUTTON, &MainWindow::OnSendToModule2, this, sendTo2Btn->GetId());
    Bind(wxEVT_BUTTON, &MainWindow::OnExit, this, wxID_EXIT);

    SetSize(600, 400);
    Centre();

    // 设置为顶层窗口
    m_kiway->SetTop(this);
}

void MainWindow::OnModule1(wxCommandEvent& event) {
    std::cout << "Opening Module 1..." << std::endl;

    if (!m_module1Editor) {
        m_module1Editor = m_kiway->Player(FRAME_T::FRAME_MODULE1_EDITOR, true, this);
        if (m_module1Editor) {
            m_module1Editor->Show(true);
            m_module1Editor->Bind(wxEVT_CLOSE_WINDOW, &MainWindow::OnModule1Closed, this);
            m_module1Editor->Bind(wxEVT_DESTROY, &MainWindow::OnModule1Destroyed, this);
        }
    }
    else {
        m_module1Editor->Raise();
    }
}

void MainWindow::OnModule2(wxCommandEvent& event) {
    std::cout << "Opening Module 2..." << std::endl;

    if (!m_module2Viewer) {
        m_module2Viewer = m_kiway->Player(FRAME_T::FRAME_MODULE2_VIEWER, true, this);
        if (m_module2Viewer) {
            m_module2Viewer->Show(true);
            m_module2Viewer->Bind(wxEVT_CLOSE_WINDOW, &MainWindow::OnModule2Closed, this);
            m_module2Viewer->Bind(wxEVT_DESTROY, &MainWindow::OnModule2Destroyed, this);
        }
    }
    else {
        m_module2Viewer->Raise();
    }
}

void MainWindow::OnSendToModule1(wxCommandEvent& event) {
    std::string message = m_messageText->GetValue().ToStdString();
    std::cout << "Sending message to Module 1: " << message << std::endl;

    m_kiway->ExpressMail(FRAME_T::FRAME_MODULE1_EDITOR,
        static_cast<int>(MAIL_T::MAIL_LOAD_DATA),
        message);
}

void MainWindow::OnSendToModule2(wxCommandEvent& event) {
    std::string message = m_messageText->GetValue().ToStdString();
    std::cout << "Sending message to Module 2: " << message << std::endl;

    m_kiway->ExpressMail(FRAME_T::FRAME_MODULE2_VIEWER,
        static_cast<int>(MAIL_T::MAIL_LOAD_DATA),
        message);
}

void MainWindow::OnExit(wxCommandEvent& event) {
    Close(true);
}

void MainWindow::OnModule1Closed(wxCloseEvent& event) {
    m_module1Editor = nullptr;
    event.Skip();
}

void MainWindow::OnModule1Destroyed(wxWindowDestroyEvent& event) {
    m_module1Editor = nullptr;
}

void MainWindow::OnModule2Closed(wxCloseEvent& event) {
    m_module2Viewer = nullptr;
    event.Skip();
}

void MainWindow::OnModule2Destroyed(wxWindowDestroyEvent& event) {
    m_module2Viewer = nullptr;
}

wxIMPLEMENT_APP(MyApp);
