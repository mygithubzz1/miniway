#ifndef MODULE1_H_
#define MODULE1_H_

#include "kiway.h"
#include "kiway_player.h"
#include <wx/wx.h>

// 模块1的编辑器窗口
class MODULE1_EDITOR : public KIWAY_PLAYER {
public:
    MODULE1_EDITOR(wxWindow* aParent, KIWAY* aKiway);
    virtual ~MODULE1_EDITOR();

    // 实现消息接收
    void KiwayMailIn(KIWAY_EXPRESS& aEvent) override;

    // 添加一些模块1特定的方法
    void LoadData(const std::string& data);
    void SaveData();

private:
    wxTextCtrl* m_textCtrl;
    wxButton* m_saveButton;

    void OnSave(wxCommandEvent& event);
    void OnExit(wxCommandEvent& event);
};

// 模块1的KIFACE实现
struct MODULE1_IFACE : public KIFACE {
    bool OnKifaceStart(void* aProgram, int aCtlBits, KIWAY* aKiway) override;
    void OnKifaceEnd() override;
    wxWindow* CreateKiWindow(wxWindow* aParent, int aClassId,
        KIWAY* aKiway, int aCtlBits = 0) override;
};

// DLL导出函数
extern "C" {
    KIFACE* KIFACE_1(int* aKIFACEversion, int aKIWAYversion, void* aProgram);
}

#endif // MODULE1_H_