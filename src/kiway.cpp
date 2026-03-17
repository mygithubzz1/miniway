#include "kiway.h"
#include "kiway_player.h"
#include "kiway_express.h"
#include <iostream>
#include <wx/dynlib.h>
#include <wx/wx.h>

KIWAY::KIWAY(int aCtlBits) : m_ctl(aCtlBits), m_top(nullptr) {}

KIWAY::~KIWAY() {
    // 清理所有模块
    for (auto& pair : m_kiface) {
        if (pair.second) {
            pair.second->OnKifaceEnd();
            delete pair.second;
        }
    }

    // 不主动删除窗口，交由 wxWidgets 管理；只清空映射
    m_players.clear();
}

KIFACE* KIWAY::KiFACE(FACE_T aFaceId, bool doLoad) {
    auto it = m_kiface.find(aFaceId);
    if (it != m_kiface.end()) {
        return it->second;
    }

    if (doLoad) {
        return loadModule(aFaceId);
    }

    return nullptr;
}

std::string KIWAY::getDllPath(FACE_T aFaceId) {
    switch (aFaceId) {
    case FACE_T::FACE_MODULE1:
        return "module1.dll";
    case FACE_T::FACE_MODULE2:
        return "module2.dll";
    default:
        return "";
    }
}

KIFACE* KIWAY::loadModule(FACE_T aFaceId) {
    std::string dllPath = getDllPath(aFaceId);
    if (dllPath.empty()) {
        std::cerr << "Unknown module type: " << static_cast<int>(aFaceId) << std::endl;
        return nullptr;
    }

    // 加载动态库
    wxDynamicLibrary dll;
    if (!dll.Load(wxString::FromUTF8(dllPath.c_str()), wxDL_VERBATIM | wxDL_NOW)) {
        std::cerr << "Failed to load DLL: " << dllPath << std::endl;
        return nullptr;
    }

    // 获取KIFACE获取函数
    KIFACE_GETTER_FUNC ki_getter = (KIFACE_GETTER_FUNC)dll.GetSymbol(wxT("KIFACE_1"));
    if (!ki_getter) {
        std::cerr << "Failed to find KIFACE_1 function in DLL: " << dllPath << std::endl;
        dll.Unload();
        return nullptr;
    }

    // 调用获取函数
    int kifaceVersion = 0;
    KIFACE* kiface = ki_getter(&kifaceVersion, KIFACE_VERSION, nullptr);

    if (!kiface || kifaceVersion != KIFACE_VERSION) {
        std::cerr << "KIFACE version mismatch in DLL: " << dllPath << std::endl;
        dll.Unload();
        return nullptr;
    }

    // 初始化模块
    if (!kiface->OnKifaceStart(nullptr, m_ctl, this)) {
        std::cerr << "Module initialization failed: " << dllPath << std::endl;
        delete kiface;
        dll.Unload();
        return nullptr;
    }

    // 保存模块实例
    m_kiface[aFaceId] = kiface;

    // 分离DLL句柄，保持DLL加载状态
    dll.Detach();

    std::cout << "Successfully loaded module: " << dllPath << std::endl;
    return kiface;
}

KIWAY_PLAYER* KIWAY::Player(FRAME_T aFrameType, bool doCreate, wxWindow* aParent) {
    auto it = m_players.find(aFrameType);
    if (it != m_players.end()) {
        return it->second;
    }

    if (doCreate) {
        // 确定对应的模块类型
        FACE_T faceType;
        switch (aFrameType) {
        case FRAME_T::FRAME_MODULE1_EDITOR:
            faceType = FACE_T::FACE_MODULE1;
            break;
        case FRAME_T::FRAME_MODULE2_VIEWER:
            faceType = FACE_T::FACE_MODULE2;
            break;
        default:
            std::cerr << "Unknown frame type: " << static_cast<int>(aFrameType) << std::endl;
            return nullptr;
        }

        // 获取模块
        KIFACE* kiface = KiFACE(faceType, true);
        if (!kiface) {
            std::cerr << "Failed to get KIFACE for frame type: " << static_cast<int>(aFrameType) << std::endl;
            return nullptr;
        }

        // 创建窗口
        wxWindow* window = kiface->CreateKiWindow(aParent, static_cast<int>(aFrameType), this, 0);
        if (!window) {
            std::cerr << "Failed to create window for frame type: " << static_cast<int>(aFrameType) << std::endl;
            return nullptr;
        }

        KIWAY_PLAYER* player = dynamic_cast<KIWAY_PLAYER*>(window);
        if (!player) {
            std::cerr << "Created window is not a KIWAY_PLAYER" << std::endl;
            delete window;
            return nullptr;
        }

        m_players[aFrameType] = player;
        // 绑定关闭事件，提前注销，避免仅隐藏或延迟销毁导致复用旧指针
        player->Bind(wxEVT_CLOSE_WINDOW, [this, player](wxCloseEvent& e) {
            this->UnregisterPlayer(player);
            e.Skip();
        });
        // 绑定销毁事件，自动注销
        player->Bind(wxEVT_DESTROY, [this, player](wxWindowDestroyEvent& e) {
            this->UnregisterPlayer(player);
            e.Skip();
        });
        std::cout << "Successfully created player: " << static_cast<int>(aFrameType) << std::endl;
        return player;
    }

    return nullptr;
}

void KIWAY::ExpressMail(FRAME_T aDestination, int aCommand,
    const std::string& aPayload, wxWindow* aSource) {
    KIWAY_EXPRESS event(aDestination, static_cast<MAIL_T>(aCommand), aPayload);
    ProcessEvent(event);
}

bool KIWAY::ProcessEvent(KIWAY_EXPRESS& aEvent) {
    // 查找目标窗口并传递消息
    auto it = m_players.find(aEvent.Dest());
    if (it != m_players.end()) {
        it->second->KiwayMailIn(aEvent);
        return true;
    }

    std::cout << "No player found for destination: " << static_cast<int>(aEvent.Dest()) << std::endl;
    return false;
}

void KIWAY::UnregisterPlayer(KIWAY_PLAYER* player) {
    for (auto it = m_players.begin(); it != m_players.end();) {
        if (it->second == player) {
            it = m_players.erase(it);
        } else {
            ++it;
        }
    }
}
