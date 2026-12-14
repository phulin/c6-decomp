#include "GameCore/Definition/barbarian_tribe_extra_unit.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21ea630
void BarbarianTribe_ExtraUnit::SetTribeType(const char* tribeType) {
    m_TribeType = tribeType ? tribeType : "";
    m_TribeTypeHash = tribeType ? c6::initialization::MakeHash(tribeType) : 0;
}

// Linux XP2 RVA 0x21ea670
void BarbarianTribe_ExtraUnit::SetUnitType(const char* unitType) {
    m_UnitType = unitType ? unitType : "";
    m_UnitTypeHash = unitType ? c6::initialization::MakeHash(unitType) : 0;
}

// Linux XP2 RVA 0x2222910
BarbarianTribe_ExtraUnit::BarbarianTribe_ExtraUnit() = default;

// Linux XP2 RVA 0x22789c0
// Linux XP2 RVA 0x22789f0
BarbarianTribe_ExtraUnit::~BarbarianTribe_ExtraUnit() = default;

// Linux XP2 RVA 0x231ad60
void BarbarianTribe_ExtraUnit::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition
