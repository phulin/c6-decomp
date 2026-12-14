#pragma once

#include "XP2/Types.hpp"

namespace GameCore::Reporting::Notification {

class Type {
public:
    // XP2 declaration 0x242b880
    Type(unsigned int hType);
private:
    unsigned int m_hType;  // 0x0
    unsigned int m_hSubType;  // 0x4
};

} // namespace GameCore::Reporting::Notification
