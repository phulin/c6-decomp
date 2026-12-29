#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x1fe5870
inline uint32 Unit::GetDomainHash() const {
    return m_DomainHash;
}

// Linux XP2 RVA 0x1fe2730
inline bool Unit::IsMustPurchase() const { return m_MustPurchase; }

// Linux XP2 RVA 0x21c11a0
inline const GameCore::Definition::Resource * Unit::GetStrategicResourceReference() const { return m_StrategicResourceReference; }

// Linux XP2 RVA 0x1fcccb0
inline uint32 Unit::GetCollectionIndex() const {
    return m_CollectionIndex;
}

// Linux XP2 RVA 0x1fe4c20
inline int32 Unit::GetCombat() const {
    return m_Combat;
}

// Linux XP2 RVA 0x1fe4c30
inline int32 Unit::GetBombard() const {
    return m_Bombard;
}

// Linux XP2 RVA 0x1fe52c0
inline uint32 Unit::GetTypeHash() const {
    return m_UnitTypeHash;
}

// Linux XP2 RVA 0x1fe56b0
inline int32 Unit::GetRangedCombat() const {
    return m_RangedCombat;
}

// Linux XP2 RVA 0x20df1d0
inline int32 Unit::GetBaseMoves() const {
    return m_BaseMoves;
}

// Linux XP2 RVA 0x1fe2680
inline const GameCore::Definition::Technology * Unit::GetPrereqTechReference() const {
    return m_PrereqTechReference;
}

// Linux XP2 RVA 0x242d1e0
inline uint32 Unit::GetPromotionClassHash() const {
    return m_PromotionClassHash;
}

// Linux XP2 RVA 0x29d3d70
inline bool Unit::IsFoundReligion() const {
    return m_FoundReligion;
}

// Linux XP2 RVA 0x20b4490
inline bool Unit::IsSpy() const {
    return m_Spy;
}

// Linux XP2 RVA 0x200ddf0
inline bool Unit::IsMakeTradeRoute() const {
    return m_MakeTradeRoute;
}

// Linux XP2 RVA 0x203b6f0
inline int32 Unit::GetParkCharges() const {
    return m_ParkCharges;
}

} // namespace GameCore::Definition
