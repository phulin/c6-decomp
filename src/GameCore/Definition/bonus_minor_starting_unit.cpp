#include "GameCore/Definition/bonus_minor_starting_unit.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21eb310
void BonusMinorStartingUnit::SetDistrict(const char* district) {
    m_District = district ? district : "";
    m_DistrictHash = district ? c6::initialization::MakeHash(district) : 0;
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
