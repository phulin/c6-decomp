#include "GameCore/Definition/StartingBuilding.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2218740
void StartingBuilding::SetBuilding(const char* building) {
    m_Building = building ? building : "";
}

// Linux XP2 RVA 0x2218760
void StartingBuilding::SetDistrict(const char* district) {
    if (district) m_District = district;
    else m_District.reset();
}

// Linux XP2 RVA 0x22187c0
void StartingBuilding::SetEra(const char* era) {
    m_Era = era ? era : "";
}

// Linux XP2 RVA 0x22187e0
void StartingBuilding::SetMinDifficulty(const char* minDifficulty) {
    if (minDifficulty) m_MinDifficulty = minDifficulty;
    else m_MinDifficulty.reset();
}

// Linux XP2 RVA 0x226f5c0
StartingBuilding::StartingBuilding() = default;

// Linux XP2 RVA 0x22806d0
// Linux XP2 RVA 0x2280710
StartingBuilding::~StartingBuilding() = default;

// Linux XP2 RVA 0x231e680
void StartingBuilding::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x2286010
    [[nodiscard]] std::int32_t StartingBuilding::GetDatabaseRowId() const { return m_DatabaseRowId; }

    // Linux XP2 RVA 0x226f650
    void StartingBuilding::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x2307c30
    void StartingBuilding::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x226f660
    void StartingBuilding::SetIsMinorOnly(bool minorOnly) { m_MinorOnly = minorOnly; }

    // Linux XP2 RVA 0x23211d0
    void StartingBuilding::SetBuildingReference(const Building* buildingReference) { m_BuildingReference = buildingReference; }

    // Linux XP2 RVA 0x2321200
    void StartingBuilding::SetDifficultyReference(const Difficulty* difficultyReference) { m_DifficultyReference = difficultyReference; }

    // Linux XP2 RVA 0x2321230
    void StartingBuilding::SetDistrictReference(const District* districtReference) { m_DistrictReference = districtReference; }

    // Linux XP2 RVA 0x2321260
    void StartingBuilding::SetEraReference(const Era* eraReference) { m_EraReference = eraReference; }

    // Linux XP2 RVA 0x2b2c670
    [[nodiscard]] const Building* StartingBuilding::GetBuildingReference() const { return m_BuildingReference; }

    // Linux XP2 RVA 0x2b2c690
    [[nodiscard]] const Difficulty* StartingBuilding::GetDifficultyReference() const { return m_DifficultyReference; }

    // Linux XP2 RVA 0x2b2c680
    [[nodiscard]] const District* StartingBuilding::GetDistrictReference() const { return m_DistrictReference; }

    // Linux XP2 RVA 0x2b2c6a0
    [[nodiscard]] bool StartingBuilding::IsMinorOnly() const { return m_MinorOnly; }

}
