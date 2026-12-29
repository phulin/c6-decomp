#pragma once

#include "Civ6/Src/GameCore/Shared/Reporting_Event_Units.h"

namespace GameCore::Reporting::Event {

// Linux XP2 RVA 0x2c439d0
inline const ParameterMap& UnitMoved::Get() {
    return m_kParameters;
}

} // namespace GameCore::Reporting::Event
