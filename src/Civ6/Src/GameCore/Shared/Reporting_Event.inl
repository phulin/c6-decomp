#pragma once

#include "Civ6/Src/GameCore/Shared/Reporting_Event.h"

namespace GameCore::Reporting::Event {

// Linux XP2 RVA 0x2021020
inline Type::Type(uint hType) {
    m_hType = hType;
    m_hSubType = 0;
}

// Linux XP2 RVA 0x206dd00
inline Type::Type(uint hType, uint hSubType) {
    m_hType = hType;
    m_hSubType = hSubType;
}

} // namespace GameCore::Reporting::Event
