#ifndef KIWAY_PLAYER_H_
#define KIWAY_PLAYER_H_

#include <wx/wx.h>
#include "kiway_express.h"

class KIWAY;

// 窗口基类
class KIWAY_PLAYER : public wxFrame {
public:
    KIWAY_PLAYER(wxWindow* aParent, KIWAY* aKiway, const wxString& aTitle);
    virtual ~KIWAY_PLAYER();

    // 获取 KIWAY
    KIWAY* Kiway() const { return m_kiway; }

    // 接收消息（纯虚函数，子类必须实现）
    virtual void KiwayMailIn(KIWAY_EXPRESS& aEvent) = 0;

protected:
    KIWAY* m_kiway;
};

#endif // KIWAY_PLAYER_H_