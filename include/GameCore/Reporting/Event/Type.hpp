#pragma once

#include "XP2/Types.hpp"

namespace GameCore::Reporting::Event {

class Type {
public:
    Type(unsigned int hType);
    Type(unsigned int hType, unsigned int hSubType);
    unsigned int m_hType;  // 0x0
    unsigned int m_hSubType;  // 0x4
};

} // namespace GameCore::Reporting::Event
