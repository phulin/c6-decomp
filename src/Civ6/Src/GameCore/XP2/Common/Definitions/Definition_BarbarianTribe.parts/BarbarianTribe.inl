#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianTribe.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2829580
inline int32 BarbarianTribe::GetCityAttackBoldness() const {
    return m_CityAttackBoldness;
}

// Linux XP2 RVA 0x2829600
inline int32 BarbarianTribe::GetRaidingBoldness() const {
    return m_RaidingBoldness;
}

// Linux XP2 RVA 0x2832fc0
inline const BarbarianTribeNameReferenceCollection & BarbarianTribe::GetTribeNames() const {
    return m_TribeNames;
}

// Linux XP2 RVA 0x263cf60
inline uint32 BarbarianTribe::GetCollectionIndex() const {
    return m_CollectionIndex;
}

} // namespace GameCore::Definition
