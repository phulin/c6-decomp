#include "GameCore/Definition/BarbarianTribe_UnitCondition.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21eacd0
void BarbarianTribe_UnitCondition::SetReplacesUnitType(const char* replacesUnitType) {
    if (replacesUnitType) m_ReplacesUnitType = replacesUnitType;
    else m_ReplacesUnitType.reset();
    m_ReplacesUnitTypeHash = replacesUnitType ? c6::initialization::MakeHash(replacesUnitType) : 0;
}

// Linux XP2 RVA 0x21ead50
void BarbarianTribe_UnitCondition::SetTribeType(const char* tribeType) {
    m_TribeType = tribeType ? tribeType : "";
    m_TribeTypeHash = tribeType ? c6::initialization::MakeHash(tribeType) : 0;
}

// Linux XP2 RVA 0x21ead90
void BarbarianTribe_UnitCondition::SetUnitType(const char* unitType) {
    m_UnitType = unitType ? unitType : "";
    m_UnitTypeHash = unitType ? c6::initialization::MakeHash(unitType) : 0;
}

// Linux XP2 RVA 0x2222cf0
BarbarianTribe_UnitCondition::BarbarianTribe_UnitCondition() = default;

// Linux XP2 RVA 0x2278ad0
// Linux XP2 RVA 0x2278b10
BarbarianTribe_UnitCondition::~BarbarianTribe_UnitCondition() = default;

// XP2 pending 0x231ade0
void BarbarianTribe_UnitCondition::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231ade0: ret
    */
    xp2::unimplemented(0x231ade0);
}

// Linux XP2 RVA 0x263d550
const char* BarbarianTribe_UnitCondition::GetReplacesUnitType() const {
    return m_ReplacesUnitType ? m_ReplacesUnitType->c_str() : nullptr;
}

} // namespace GameCore::Definition
