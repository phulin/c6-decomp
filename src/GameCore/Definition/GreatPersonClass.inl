#pragma once

#include "GameCore/Definition/GreatPersonClass.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x20a1080
inline uint32 GreatPersonClass::GetCollectionIndex() const {
    return m_CollectionIndex;
}

// Linux XP2 RVA 0x29d3d30
inline const GameCore::Definition::Unit * GreatPersonClass::GetUnitReference() const { return m_UnitReference; }

} // namespace GameCore::Definition
