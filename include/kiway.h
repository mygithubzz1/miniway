#ifndef KIWAY_H_
#define KIWAY_H_

#include <string>
#include <map>
#include <memory>

#include "frame_type.h"

class wxWindow;
class KIWAY_PLAYER;
class KIFACE;
class KIWAY_EXPRESS;

// 模块类型枚举
enum class FACE_T {
    FACE_MODULE1 = 1,
    FACE_MODULE2 = 2,
    FACE_COUNT
};

// KIFACE 版本
#define KIFACE_VERSION 1

// KIFACE 获取函数类型
typedef KIFACE* (*KIFACE_GETTER_FUNC)(int* aKIFACEversion, int aKIWAYversion, void* aProgram);

// KIFACE 接口定义
struct KIFACE {
    virtual ~KIFACE() = default;

    // 模块初始化
    virtual bool OnKifaceStart(void* aProgram, int aCtlBits, class KIWAY* aKiway) = 0;

    // 模块结束
    virtual void OnKifaceEnd() = 0;

    // 创建窗口
    virtual wxWindow* CreateKiWindow(wxWindow* aParent, int aClassId,
        class KIWAY* aKiway, int aCtlBits = 0) = 0;
};

// KIWAY 类定义
class KIWAY {
public:
    KIWAY(int aCtlBits);
    ~KIWAY();

    // 获取模块
    KIFACE* KiFACE(FACE_T aFaceId, bool doLoad = true);

    // 创建窗口
    KIWAY_PLAYER* Player(FRAME_T aFrameType, bool doCreate = true,
        wxWindow* aParent = nullptr);

    // 发送消息
    void ExpressMail(FRAME_T aDestination, int aCommand,
        const std::string& aPayload,
        wxWindow* aSource = nullptr);

    // 处理事件
    bool ProcessEvent(KIWAY_EXPRESS& aEvent);

    // 设置顶层窗口
    void SetTop(wxWindow* aTop) { m_top = aTop; }

    // 注销已销毁的窗口
    void UnregisterPlayer(KIWAY_PLAYER* player);

private:
    int m_ctl;
    wxWindow* m_top;
    std::map<FACE_T, KIFACE*> m_kiface;
    std::map<FRAME_T, KIWAY_PLAYER*> m_players;

    // 加载DLL模块
    KIFACE* loadModule(FACE_T aFaceId);
    // 获取DLL路径
    std::string getDllPath(FACE_T aFaceId);
};

#endif // KIWAY_H_
