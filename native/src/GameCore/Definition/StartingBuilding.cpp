#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/StartingBuilding.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Difficulty.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Era.hpp"

// Linux XP2 RVA 0x226f650
void GameCore::Definition::StartingBuilding::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x226f660
void GameCore::Definition::StartingBuilding::SetIsMinorOnly(bool minorOnly) {
    this->m_MinorOnly = minorOnly;
}

// Linux XP2 RVA 0x2286010
int32 GameCore::Definition::StartingBuilding::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x2307c30
void GameCore::Definition::StartingBuilding::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x2b2c6a0
bool GameCore::Definition::StartingBuilding::IsMinorOnly() const {
    return m_MinorOnly;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x2218740
void StartingBuilding::SetBuilding(const char * building) {
    if (building) {
        m_Building = building;
    } else {
        m_Building.Empty();
    }
}

// Linux XP2 RVA 0x2218760
void StartingBuilding::SetDistrict(const char * district) {
    if (district) m_District = district;
    else m_District.Clear();
}

// Linux XP2 RVA 0x22187c0
void StartingBuilding::SetEra(const char * era) {
    if (era) {
        m_Era = era;
    } else {
        m_Era.Empty();
    }
}

// Linux XP2 RVA 0x22187e0
void StartingBuilding::SetMinDifficulty(const char * minDifficulty) {
    if (minDifficulty) m_MinDifficulty = minDifficulty;
    else m_MinDifficulty.Clear();
}

// Linux XP2 RVA 0x231e680
void StartingBuilding::ResolveProperties(::Database::IDatabaseQuery1 *) {}

// Linux XP2 RVA 0x23211d0
void StartingBuilding::SetBuildingReference(const GameCore::Definition::Building * buildingReference) { m_BuildingReference = buildingReference; }

// Linux XP2 RVA 0x2321200
void StartingBuilding::SetDifficultyReference(const GameCore::Definition::Difficulty * difficultyReference) { m_DifficultyReference = difficultyReference; }

// Linux XP2 RVA 0x2321230
void StartingBuilding::SetDistrictReference(const GameCore::Definition::District * districtReference) { m_DistrictReference = districtReference; }

// Linux XP2 RVA 0x2321260
void StartingBuilding::SetEraReference(const GameCore::Definition::Era * eraReference) { m_EraReference = eraReference; }

// Linux XP2 RVA 0x2b2c670
const GameCore::Definition::Building * StartingBuilding::GetBuildingReference() const { return m_BuildingReference; }

// Linux XP2 RVA 0x2b2c680
const GameCore::Definition::District * StartingBuilding::GetDistrictReference() const { return m_DistrictReference; }

// Linux XP2 RVA 0x2b2c690
const GameCore::Definition::Difficulty * StartingBuilding::GetDifficultyReference() const { return m_DifficultyReference; }

// Linux XP2 RVA 0x226f5c0
StartingBuilding::StartingBuilding() = default;

// Linux XP2 RVA 0x22806d0
// Linux XP2 RVA 0x2280710
StartingBuilding::~StartingBuilding() = default;

} // namespace GameCore::Definition
