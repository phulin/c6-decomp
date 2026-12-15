#include "GameCore/Definition/BonusMinorStartingUnit.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21eb310
void BonusMinorStartingUnit::SetDistrict(const char* district) {
    m_District = district ? district : "";
    m_DistrictHash = district ? GameCore::Utilities::MakeHash(district) : 0;
}

// Linux XP2 RVA 0x21eb350
void BonusMinorStartingUnit::SetEra(const char* era) {
    m_Era = era ? era : "";
}

// Linux XP2 RVA 0x21eb370
void BonusMinorStartingUnit::SetMinDifficulty(const char* minDifficulty) {
    if (minDifficulty) m_MinDifficulty = minDifficulty;
    else m_MinDifficulty.reset();
}

// Linux XP2 RVA 0x21eb3d0
void BonusMinorStartingUnit::SetUnit(const char* unit) {
    m_Unit = unit ? unit : "";
}

// Linux XP2 RVA 0x2223150
BonusMinorStartingUnit::BonusMinorStartingUnit() = default;

// Linux XP2 RVA 0x2278c70
// Linux XP2 RVA 0x2278cb0
BonusMinorStartingUnit::~BonusMinorStartingUnit() = default;

// Linux XP2 RVA 0x231af10
void BonusMinorStartingUnit::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x2284140
    [[nodiscard]] std::int32_t BonusMinorStartingUnit::GetDatabaseRowId() const { return m_DatabaseRowId; }

    // Linux XP2 RVA 0x22231e0
    void BonusMinorStartingUnit::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22af8a0
    void BonusMinorStartingUnit::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x22231f0
    void BonusMinorStartingUnit::SetDifficultyDelta(float difficultyDelta) { m_DifficultyDelta = difficultyDelta; }

    // Linux XP2 RVA 0x2223200
    void BonusMinorStartingUnit::SetIsOnDistrictCreated(bool onDistrictCreated) { m_OnDistrictCreated = onDistrictCreated; }

    // Linux XP2 RVA 0x2223210
    void BonusMinorStartingUnit::SetQuantity(std::int32_t quantity) { m_Quantity = quantity; }

    // Linux XP2 RVA 0x2284160
    void BonusMinorStartingUnit::SetDifficultyReference(const Difficulty* difficultyReference) { m_DifficultyReference = difficultyReference; }

    // Linux XP2 RVA 0x22841f0
    void BonusMinorStartingUnit::SetEraReference(const Era* eraReference) { m_EraReference = eraReference; }

    // Linux XP2 RVA 0x2284220
    void BonusMinorStartingUnit::SetUnitReference(const Unit* unitReference) { m_UnitReference = unitReference; }

    // Linux XP2 RVA 0x2b2c420
    [[nodiscard]] float BonusMinorStartingUnit::GetDifficultyDelta() const { return m_DifficultyDelta; }

    // Linux XP2 RVA 0x2b2c410
    [[nodiscard]] const Difficulty* BonusMinorStartingUnit::GetDifficultyReference() const { return m_DifficultyReference; }

    // Linux XP2 RVA 0x2b2c3f0
    [[nodiscard]] const Unit* BonusMinorStartingUnit::GetUnitReference() const { return m_UnitReference; }

    // Linux XP2 RVA 0x2b2c430
    [[nodiscard]] bool BonusMinorStartingUnit::IsOnDistrictCreated() const { return m_OnDistrictCreated; }

    // Linux XP2 RVA 0x2b2c440
    [[nodiscard]] std::uint32_t BonusMinorStartingUnit::GetDistrictHash() const { return m_DistrictHash; }

    // Linux XP2 RVA 0x2b2c400
    [[nodiscard]] std::int32_t BonusMinorStartingUnit::GetQuantity() const { return m_Quantity; }

}
