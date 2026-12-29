#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x1fccc60
inline uint32 Building::GetCollectionIndex() const {
    return m_CollectionIndex;
}

// Linux XP2 RVA 0x1fe2990
inline bool Building::IsIsWonder() const {
    return m_IsWonder;
}

// Linux XP2 RVA 0x1fe2ac0
inline int32 Building::GetMaxWorldInstances() const {
    return m_MaxWorldInstances;
}

// Linux XP2 RVA 0x1fe2ad0
inline int32 Building::GetMaxPlayerInstances() const {
    return m_MaxPlayerInstances;
}

// Linux XP2 RVA 0x2003800
inline int32 Building::GetCost() const {
    return m_Cost;
}

// Linux XP2 RVA 0x28c52f0
inline bool Building::IsAllowsHolyCity() const {
    return m_AllowsHolyCity;
}

// Linux XP2 RVA 0x26ac1f0
inline const BuildingReplaceReferenceCollection & Building::GetReplacesCollection() const {
    return m_ReplacesCollection;
}

// Linux XP2 RVA 0x2059730
inline const Building_GreatWorkReferenceCollection & Building::GetGreatWorkCollection() const {
    return m_GreatWorkCollection;
}

// Linux XP2 RVA 0x285fb70
inline bool Building::IsCapital() const {
    return m_Capital;
}

// Linux XP2 RVA 0x2bf6960
inline const Building_CitizenYieldChangeReferenceCollection & Building::GetCitizenYieldChangesReference() const {
    return m_CitizenYieldChangesReference;
}

// Linux XP2 RVA 0x21d5460
inline int32 Building::GetHousing() const {
    return m_Housing;
}

// Linux XP2 RVA 0x21d5370
inline int32 Building::GetEntertainment() const {
    return m_Entertainment;
}

} // namespace GameCore::Definition
