#pragma once

#include "GameCore/Definition/Resource.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x20dff10
inline const UnitReferenceCollection & Resource::GetStrategicUnitCollection() const {
    return m_StrategicUnitCollection;
}

} // namespace GameCore::Definition
