#pragma once
#include "GameCore/Definition/StartingBuilding.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Difficulty.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Era.hpp"
inline void GameCore::Definition::StartingBuilding::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::StartingBuilding::SetIsMinorOnly(bool minorOnly) {
    this->m_MinorOnly = minorOnly;
}
inline int32 GameCore::Definition::StartingBuilding::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::StartingBuilding::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline bool GameCore::Definition::StartingBuilding::IsMinorOnly() const {
    return m_MinorOnly;
}
namespace GameCore::Definition {
inline void StartingBuilding::SetBuilding(const char * building) {
    if (building) {
        m_Building = building;
    } else {
        m_Building.Empty();
    }
}
}
namespace GameCore::Definition {
inline void StartingBuilding::SetEra(const char * era) {
    if (era) {
        m_Era = era;
    } else {
        m_Era.Empty();
    }
}
}
namespace GameCore::Definition {
inline void StartingBuilding::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
inline void StartingBuilding::SetBuildingReference(const GameCore::Definition::Building * buildingReference) { m_BuildingReference = buildingReference; }
}
namespace GameCore::Definition {
inline void StartingBuilding::SetDifficultyReference(const GameCore::Definition::Difficulty * difficultyReference) { m_DifficultyReference = difficultyReference; }
}
namespace GameCore::Definition {
inline void StartingBuilding::SetDistrictReference(const GameCore::Definition::District * districtReference) { m_DistrictReference = districtReference; }
}
namespace GameCore::Definition {
inline void StartingBuilding::SetEraReference(const GameCore::Definition::Era * eraReference) { m_EraReference = eraReference; }
}
namespace GameCore::Definition {
inline const GameCore::Definition::Building * StartingBuilding::GetBuildingReference() const { return m_BuildingReference; }
}
namespace GameCore::Definition {
inline const GameCore::Definition::District * StartingBuilding::GetDistrictReference() const { return m_DistrictReference; }
}
namespace GameCore::Definition {
inline const GameCore::Definition::Difficulty * StartingBuilding::GetDifficultyReference() const { return m_DifficultyReference; }
}
namespace GameCore::Definition {
inline StartingBuilding::~StartingBuilding() = default;
}
