#pragma once

#include "GameCore/Reporting/Notification/Instance.hpp"

namespace GameCore::Reporting::Notification {

// Linux XP2 RVA 0x2722dc0
inline GameCore::Notifications::Types Instance::GetType() const { return m_eType; }

} // namespace GameCore::Reporting::Notification
