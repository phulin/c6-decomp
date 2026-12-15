#include "GameCore/Definition/MajorStartingUnit.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2201b90
void MajorStartingUnit::SetDistrict(const char* district) {
    m_District = district ? district : "";
    m_DistrictHash = district ? GameCore::Utilities::MakeHash(district) : 0;
}

// Linux XP2 RVA 0x2201bd0
void MajorStartingUnit::SetEra(const char* era) {
    m_Era = era ? era : "";
}

// Linux XP2 RVA 0x2201bf0
void MajorStartingUnit::SetMinDifficulty(const char* minDifficulty) {
    if (minDifficulty) m_MinDifficulty = minDifficulty;
    else m_MinDifficulty.reset();
}

// Linux XP2 RVA 0x2201c50
void MajorStartingUnit::SetUnit(const char* unit) {
    m_Unit = unit ? unit : "";
}

// Linux XP2 RVA 0x223e210
MajorStartingUnit::MajorStartingUnit() = default;

// Linux XP2 RVA 0x227dd30
// Linux XP2 RVA 0x227dd70
MajorStartingUnit::~MajorStartingUnit() = default;

// Linux XP2 RVA 0x231cdc0
void MajorStartingUnit::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x2291390
    [[nodiscard]] std::int32_t MajorStartingUnit::GetDatabaseRowId() const { return m_DatabaseRowId; }

    // Linux XP2 RVA 0x223e2a0
    void MajorStartingUnit::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22e3dd0
    void MajorStartingUnit::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x223e2b0
    void MajorStartingUnit::SetIsAiOnly(bool aiOnly) { m_AiOnly = aiOnly; }

    // Linux XP2 RVA 0x223e2c0
    void MajorStartingUnit::SetDifficultyDelta(float difficultyDelta) { m_DifficultyDelta = difficultyDelta; }

    // Linux XP2 RVA 0x223e2d0
    void MajorStartingUnit::SetIsNotStartTile(bool notStartTile) { m_NotStartTile = notStartTile; }

    // Linux XP2 RVA 0x223e2e0
    void MajorStartingUnit::SetIsOnDistrictCreated(bool onDistrictCreated) { m_OnDistrictCreated = onDistrictCreated; }

    // Linux XP2 RVA 0x223e2f0
    void MajorStartingUnit::SetQuantity(std::int32_t quantity) { m_Quantity = quantity; }

    // Linux XP2 RVA 0x2299810
    void MajorStartingUnit::SetDifficultyReference(const Difficulty* difficultyReference) { m_DifficultyReference = difficultyReference; }

    // Linux XP2 RVA 0x2299840
    void MajorStartingUnit::SetEraReference(const Era* eraReference) { m_EraReference = eraReference; }

    // Linux XP2 RVA 0x2299870
    void MajorStartingUnit::SetUnitReference(const Unit* unitReference) { m_UnitReference = unitReference; }

    // Linux XP2 RVA 0x2b2c350
    [[nodiscard]] float MajorStartingUnit::GetDifficultyDelta() const { return m_DifficultyDelta; }

    // Linux XP2 RVA 0x2b2c340
    [[nodiscard]] const Difficulty* MajorStartingUnit::GetDifficultyReference() const { return m_DifficultyReference; }

    // Linux XP2 RVA 0x2b2c320
    [[nodiscard]] const Unit* MajorStartingUnit::GetUnitReference() const { return m_UnitReference; }

    // Linux XP2 RVA 0x2b2c310
    [[nodiscard]] bool MajorStartingUnit::IsAiOnly() const { return m_AiOnly; }

    // Linux XP2 RVA 0x2b2c380
    [[nodiscard]] bool MajorStartingUnit::IsNotStartTile() const { return m_NotStartTile; }

    // Linux XP2 RVA 0x2b2c360
    [[nodiscard]] bool MajorStartingUnit::IsOnDistrictCreated() const { return m_OnDistrictCreated; }

    // Linux XP2 RVA 0x2b2c370
    [[nodiscard]] std::uint32_t MajorStartingUnit::GetDistrictHash() const { return m_DistrictHash; }

    // Linux XP2 RVA 0x2b2c330
    [[nodiscard]] std::int32_t MajorStartingUnit::GetQuantity() const { return m_Quantity; }

}
