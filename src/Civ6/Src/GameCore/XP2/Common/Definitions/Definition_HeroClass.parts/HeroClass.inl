#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_HeroClass.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x20e32f0
inline uint32 HeroClass::GetCollectionIndex() const {
    return m_CollectionIndex;
}

// Linux XP2 RVA 0x265a6a0
inline const Unit* HeroClass::GetUnitReference() const {
    return m_UnitReference;
}

} // namespace GameCore::Definition
