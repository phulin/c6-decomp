#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Reporting::Event {

class Type {
public:
    // XP2 declaration 0x2021020
    Type(unsigned int hType);
    // XP2 declaration 0x206dd00
    Type(unsigned int hType, unsigned int hSubType);
private:
    unsigned int m_hType;  // 0x0
    unsigned int m_hSubType;  // 0x4
};

} // namespace xp2::GameCore::Reporting::Event
