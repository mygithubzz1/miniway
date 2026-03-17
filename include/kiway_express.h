#ifndef KIWAY_EXPRESS_H_
#define KIWAY_EXPRESS_H_

#include <string>
#include "frame_type.h"
#include "mail_type.h"

// 消息传递事件类
class KIWAY_EXPRESS {
public:
    KIWAY_EXPRESS(FRAME_T aDestination, MAIL_T aCommand,
        const std::string& aPayload)
        : m_destination(aDestination), m_command(aCommand), m_payload(aPayload) {}

    FRAME_T Dest() const { return m_destination; }
    MAIL_T Command() const { return m_command; }
    const std::string& Payload() const { return m_payload; }

private:
    FRAME_T m_destination;
    MAIL_T m_command;
    std::string m_payload;
};

#endif // KIWAY_EXPRESS_H_