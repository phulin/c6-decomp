#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/MajorStartingUnit.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Difficulty.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x223e2a0
void GameCore::Definition::MajorStartingUnit::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x223e2b0
void GameCore::Definition::MajorStartingUnit::SetIsAiOnly(bool aiOnly) {
    this->m_AiOnly = aiOnly;
}

// Linux XP2 RVA 0x223e2c0
void GameCore::Definition::MajorStartingUnit::SetDifficultyDelta(float difficultyDelta) {
    this->m_DifficultyDelta = difficultyDelta;
}

// Linux XP2 RVA 0x223e2d0
void GameCore::Definition::MajorStartingUnit::SetIsNotStartTile(bool notStartTile) {
    this->m_NotStartTile = notStartTile;
}

// Linux XP2 RVA 0x223e2e0
void GameCore::Definition::MajorStartingUnit::SetIsOnDistrictCreated(bool onDistrictCreated) {
    this->m_OnDistrictCreated = onDistrictCreated;
}

// Linux XP2 RVA 0x223e2f0
void GameCore::Definition::MajorStartingUnit::SetQuantity(int32 quantity) {
    this->m_Quantity = quantity;
}

// Linux XP2 RVA 0x2291390
int32 GameCore::Definition::MajorStartingUnit::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x22e3dd0
void GameCore::Definition::MajorStartingUnit::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x2b2c310
bool GameCore::Definition::MajorStartingUnit::IsAiOnly() const {
    return m_AiOnly;
}

// Linux XP2 RVA 0x2b2c330
int32 GameCore::Definition::MajorStartingUnit::GetQuantity() const {
    return m_Quantity;
}

// Linux XP2 RVA 0x2b2c350
float GameCore::Definition::MajorStartingUnit::GetDifficultyDelta() const {
    return m_DifficultyDelta;
}

// Linux XP2 RVA 0x2b2c360
bool GameCore::Definition::MajorStartingUnit::IsOnDistrictCreated() const {
    return m_OnDistrictCreated;
}

// Linux XP2 RVA 0x2b2c370
uint32 GameCore::Definition::MajorStartingUnit::GetDistrictHash() const {
    return m_DistrictHash;
}

// Linux XP2 RVA 0x2b2c380
bool GameCore::Definition::MajorStartingUnit::IsNotStartTile() const {
    return m_NotStartTile;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x2201b90
void MajorStartingUnit::SetDistrict(const char * district) {
    if (district) {
        m_District = district;
        m_DistrictHash = GameCore::Utilities::MakeHash(district);
    } else {
        m_District.Empty();
        m_DistrictHash = 0;
    }
}

// Linux XP2 RVA 0x2201bd0
void MajorStartingUnit::SetEra(const char * era) {
    if (era) m_Era = era;
    else m_Era.Empty();
}

// Linux XP2 RVA 0x2201bf0
void MajorStartingUnit::SetMinDifficulty(const char * minDifficulty) {
    if (minDifficulty) m_MinDifficulty = minDifficulty;
    else m_MinDifficulty.Clear();
}

// Linux XP2 RVA 0x2201c50
void MajorStartingUnit::SetUnit(const char * unit) {
    if (unit) m_Unit = unit;
    else m_Unit.Empty();
}

// Linux XP2 RVA 0x2299810
void MajorStartingUnit::SetDifficultyReference(const GameCore::Definition::Difficulty * difficultyReference) { m_DifficultyReference = difficultyReference; }

// Linux XP2 RVA 0x2299840
void MajorStartingUnit::SetEraReference(const GameCore::Definition::Era * eraReference) { m_EraReference = eraReference; }

// Linux XP2 RVA 0x2299870
void MajorStartingUnit::SetUnitReference(const GameCore::Definition::Unit * unitReference) { m_UnitReference = unitReference; }

// Linux XP2 RVA 0x231cdc0
void MajorStartingUnit::ResolveProperties(::Database::IDatabaseQuery1 *) {}

// Linux XP2 RVA 0x2b2c320
const GameCore::Definition::Unit * MajorStartingUnit::GetUnitReference() const { return m_UnitReference; }

// Linux XP2 RVA 0x2b2c340
const GameCore::Definition::Difficulty * MajorStartingUnit::GetDifficultyReference() const { return m_DifficultyReference; }

// Linux XP2 RVA 0x223e210
MajorStartingUnit::MajorStartingUnit() = default;

// Linux XP2 RVA 0x227dd30
// Linux XP2 RVA 0x227dd70
MajorStartingUnit::~MajorStartingUnit() = default;

} // namespace GameCore::Definition
