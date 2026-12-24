#pragma once

#include "GameCore/Reporting/Event/UnitMoved.hpp"

namespace GameCore::Reporting::Event {

// Linux XP2 RVA 0x2c439d0
inline const ParameterMap& UnitMoved::Get() {
    return m_kParameters;
}

} // namespace GameCore::Reporting::Event
