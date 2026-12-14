#include "GameCore/Definition/major_starting_unit.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2201b90
void MajorStartingUnit::SetDistrict(const char* district) {
    m_District = district ? district : "";
    m_DistrictHash = district ? c6::initialization::MakeHash(district) : 0;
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
