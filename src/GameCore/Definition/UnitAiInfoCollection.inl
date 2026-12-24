#pragma once

#include "GameCore/Definition/Unit.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2166960
inline const UnitAiInfoReferenceCollection & Unit::GetAiInfoCollection() const {
    return m_AiInfoCollection;
}

} // namespace GameCore::Definition
