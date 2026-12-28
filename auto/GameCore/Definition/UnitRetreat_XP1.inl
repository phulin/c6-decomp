#pragma once
#include "GameCore/Definition/UnitRetreat_XP1.hpp"
#include "GameCore/Definition/UnitRetreat_XP1.inl"
#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"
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
inline void UnitRetreat_XP1::SetBuildingType(const char * buildingType) {
    if (buildingType) {
        m_BuildingType = buildingType;
        m_BuildingTypeHash = GameCore::Utilities::MakeHash(buildingType);
    } else {
        m_BuildingType.Clear();
        m_BuildingTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void UnitRetreat_XP1::SetImprovementType(const char * improvementType) {
    if (improvementType) {
        m_ImprovementType = improvementType;
        m_ImprovementTypeHash = GameCore::Utilities::MakeHash(improvementType);
    } else {
        m_ImprovementType.Clear();
        m_ImprovementTypeHash = 0;
    }
}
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
