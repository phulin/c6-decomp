#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/BonusMinorStartingUnit.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Difficulty.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x22231e0
void GameCore::Definition::BonusMinorStartingUnit::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x22231f0
void GameCore::Definition::BonusMinorStartingUnit::SetDifficultyDelta(float difficultyDelta) {
    this->m_DifficultyDelta = difficultyDelta;
}

// Linux XP2 RVA 0x2223200
void GameCore::Definition::BonusMinorStartingUnit::SetIsOnDistrictCreated(bool onDistrictCreated) {
    this->m_OnDistrictCreated = onDistrictCreated;
}

// Linux XP2 RVA 0x2223210
void GameCore::Definition::BonusMinorStartingUnit::SetQuantity(int32 quantity) {
    this->m_Quantity = quantity;
}

// Linux XP2 RVA 0x2284140
int32 GameCore::Definition::BonusMinorStartingUnit::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x22af8a0
void GameCore::Definition::BonusMinorStartingUnit::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x2b2c400
int32 GameCore::Definition::BonusMinorStartingUnit::GetQuantity() const {
    return m_Quantity;
}

// Linux XP2 RVA 0x2b2c420
float GameCore::Definition::BonusMinorStartingUnit::GetDifficultyDelta() const {
    return m_DifficultyDelta;
}

// Linux XP2 RVA 0x2b2c430
bool GameCore::Definition::BonusMinorStartingUnit::IsOnDistrictCreated() const {
    return m_OnDistrictCreated;
}

// Linux XP2 RVA 0x2b2c440
uint32 GameCore::Definition::BonusMinorStartingUnit::GetDistrictHash() const {
    return m_DistrictHash;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x21eb310
void BonusMinorStartingUnit::SetDistrict(const char * district) {
    if (district) {
        m_District = district;
        m_DistrictHash = GameCore::Utilities::MakeHash(district);
    } else {
        m_District.Empty();
        m_DistrictHash = 0;
    }
}

// Linux XP2 RVA 0x21eb350
void BonusMinorStartingUnit::SetEra(const char * era) {
    if (era) m_Era = era;
    else m_Era.Empty();
}

// Linux XP2 RVA 0x21eb370
void BonusMinorStartingUnit::SetMinDifficulty(const char * minDifficulty) {
    if (minDifficulty) m_MinDifficulty = minDifficulty;
    else m_MinDifficulty.Clear();
}

// Linux XP2 RVA 0x21eb3d0
void BonusMinorStartingUnit::SetUnit(const char * unit) {
    if (unit) m_Unit = unit;
    else m_Unit.Empty();
}

// Linux XP2 RVA 0x2284160
void BonusMinorStartingUnit::SetDifficultyReference(const GameCore::Definition::Difficulty * difficultyReference) { m_DifficultyReference = difficultyReference; }

// Linux XP2 RVA 0x22841f0
void BonusMinorStartingUnit::SetEraReference(const GameCore::Definition::Era * eraReference) { m_EraReference = eraReference; }

// Linux XP2 RVA 0x2284220
void BonusMinorStartingUnit::SetUnitReference(const GameCore::Definition::Unit * unitReference) { m_UnitReference = unitReference; }

// Linux XP2 RVA 0x231af10
void BonusMinorStartingUnit::ResolveProperties(::Database::IDatabaseQuery1 *) {}

// Linux XP2 RVA 0x2b2c3f0
const GameCore::Definition::Unit * BonusMinorStartingUnit::GetUnitReference() const { return m_UnitReference; }

// Linux XP2 RVA 0x2b2c410
const GameCore::Definition::Difficulty * BonusMinorStartingUnit::GetDifficultyReference() const { return m_DifficultyReference; }

// Linux XP2 RVA 0x2223150
BonusMinorStartingUnit::BonusMinorStartingUnit() = default;

// Linux XP2 RVA 0x2278c70
// Linux XP2 RVA 0x2278cb0
BonusMinorStartingUnit::~BonusMinorStartingUnit() = default;

} // namespace GameCore::Definition
