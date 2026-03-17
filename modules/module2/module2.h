#ifndef MODULE2_H_
#define MODULE2_H_

#include "kiway.h"
#include "kiway_player.h"
#include <wx/wx.h>

// 模块2的查看器窗口
class MODULE2_VIEWER : public KIWAY_PLAYER {
public:
    MODULE2_VIEWER(wxWindow* aParent, KIWAY* aKiway);
    virtual ~MODULE2_VIEWER();

    // 实现消息接收
    void KiwayMailIn(KIWAY_EXPRESS& aEvent) override;

    // 添加一些模块2特定的方法
    void UpdateView(const std::string& data);
    void ClearView();

private:
    wxTextCtrl* m_textCtrl;
    wxButton* m_clearButton;
    wxButton* m_refreshButton;

    void OnClear(wxCommandEvent& event);
    void OnRefresh(wxCommandEvent& event);
    void OnExit(wxCommandEvent& event);
};

// 模块2的KIFACE实现
struct MODULE2_IFACE : public KIFACE {
    bool OnKifaceStart(void* aProgram, int aCtlBits, KIWAY* aKiway) override;
    void OnKifaceEnd() override;
    wxWindow* CreateKiWindow(wxWindow* aParent, int aClassId,
        KIWAY* aKiway, int aCtlBits = 0) override;
};

// DLL导出函数
extern "C" {
    KIFACE* KIFACE_1(int* aKIFACEversion, int aKIWAYversion, void* aProgram);
}

#endif // MODULE2_H_