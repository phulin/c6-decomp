#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_ValidBuildUnit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_ValidBuildUnit.parts/Improvement_ValidBuildUnit.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
inline bool GameCore::Definition::Improvement_ValidBuildUnit::IsConsumesCharge() const {
    return m_ConsumesCharge;
}
inline void GameCore::Definition::Improvement_ValidBuildUnit::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::Improvement_ValidBuildUnit::SetIsConsumesCharge(bool consumesCharge) {
    this->m_ConsumesCharge = consumesCharge;
}
inline void GameCore::Definition::Improvement_ValidBuildUnit::SetIsValidRepairOnly(bool validRepairOnly) {
    this->m_ValidRepairOnly = validRepairOnly;
}
inline int32 GameCore::Definition::Improvement_ValidBuildUnit::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::Improvement_ValidBuildUnit::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline bool GameCore::Definition::Improvement_ValidBuildUnit::IsValidRepairOnly() const {
    return m_ValidRepairOnly;
}
namespace GameCore::Definition {
inline void Improvement_ValidBuildUnit::SetImprovementType(const char * improvementType) {
    if (improvementType) {
        m_ImprovementType = improvementType;
    } else {
        m_ImprovementType.Empty();
    }
}
}
namespace GameCore::Definition {
inline void Improvement_ValidBuildUnit::SetUnitType(const char * unitType) {
    if (unitType) {
        m_UnitType = unitType;
    } else {
        m_UnitType.Empty();
    }
}
}
namespace GameCore::Definition {
inline void Improvement_ValidBuildUnit::SetUnitReference(const GameCore::Definition::Unit * unitReference) { m_UnitReference = unitReference; }
}
namespace GameCore::Definition {
inline void Improvement_ValidBuildUnit::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
}
