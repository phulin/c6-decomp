#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitRetreat_XP1.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitRetreat_XP1.parts/UnitRetreat_XP1.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
inline void GameCore::Definition::UnitRetreat_XP1::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::UnitRetreat_XP1::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::UnitRetreat_XP1::GetBuildingTypeHash() const {
    return m_BuildingTypeHash;
}
inline uint32 GameCore::Definition::UnitRetreat_XP1::GetImprovementTypeHash() const {
    return m_ImprovementTypeHash;
}
namespace GameCore::Definition {
inline void UnitRetreat_XP1::SetUnitRetreatType(const char * unitRetreatType) {
    if (unitRetreatType) {
        m_UnitRetreatType = unitRetreatType;
        m_UnitRetreatTypeHash = GameCore::Utilities::MakeHash(unitRetreatType);
    } else {
        m_UnitRetreatType.Empty();
        m_UnitRetreatTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void UnitRetreat_XP1::SetUnitType(const char * unitType) {
    if (unitType) {
        m_UnitType = unitType;
        m_UnitTypeHash = GameCore::Utilities::MakeHash(unitType);
    } else {
        m_UnitType.Empty();
        m_UnitTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void UnitRetreat_XP1::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
inline const char * UnitRetreat_XP1::GetBuildingType() const { return m_BuildingType.IsValid() ? m_BuildingType.Get().c_str() : nullptr; }
}
namespace GameCore::Definition {
inline const char * UnitRetreat_XP1::GetImprovementType() const { return m_ImprovementType.IsValid() ? m_ImprovementType.Get().c_str() : nullptr; }
}
namespace GameCore::Definition {
}
