#pragma once

#include "GameCore/Reporting/Notification/Type.hpp"

namespace GameCore::Reporting::Notification {

// Linux XP2 RVA 0x242b880
inline Type::Type(uint hType)
    : m_hType(hType), m_hSubType(0) {}

} // namespace GameCore::Reporting::Notification
