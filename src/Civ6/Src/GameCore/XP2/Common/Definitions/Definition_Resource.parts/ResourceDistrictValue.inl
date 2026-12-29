#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x20dff10
inline const UnitReferenceCollection & Resource::GetStrategicUnitCollection() const {
    return m_StrategicUnitCollection;
}

} // namespace GameCore::Definition
