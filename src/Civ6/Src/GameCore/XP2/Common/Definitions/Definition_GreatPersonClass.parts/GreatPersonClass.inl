#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonClass.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x20a1080
inline uint32 GreatPersonClass::GetCollectionIndex() const {
    return m_CollectionIndex;
}

// Linux XP2 RVA 0x29d3d30
inline const GameCore::Definition::Unit * GreatPersonClass::GetUnitReference() const { return m_UnitReference; }

} // namespace GameCore::Definition
