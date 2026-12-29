#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2166960
inline const UnitAiInfoReferenceCollection & Unit::GetAiInfoCollection() const {
    return m_AiInfoCollection;
}

} // namespace GameCore::Definition
