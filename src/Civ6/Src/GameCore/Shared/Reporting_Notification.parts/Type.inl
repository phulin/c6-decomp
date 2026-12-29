#pragma once

#include "Civ6/Src/GameCore/Shared/Reporting_Notification.h"

namespace GameCore::Reporting::Notification {

// Linux XP2 RVA 0x242b880
inline Type::Type(uint hType)
    : m_hType(hType), m_hSubType(0) {}

} // namespace GameCore::Reporting::Notification
