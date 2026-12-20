#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/BarbarianTribe_UnitCondition.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x2222d70
void GameCore::Definition::BarbarianTribe_UnitCondition::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x2222d80
void GameCore::Definition::BarbarianTribe_UnitCondition::SetMaxPerTribe(int32 maxPerTribe) {
    this->m_MaxPerTribe = maxPerTribe;
}

// Linux XP2 RVA 0x22ad730
void GameCore::Definition::BarbarianTribe_UnitCondition::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x263d530
uint32 GameCore::Definition::BarbarianTribe_UnitCondition::GetTribeTypeHash() const {
    return m_TribeTypeHash;
}

// Linux XP2 RVA 0x263d540
uint32 GameCore::Definition::BarbarianTribe_UnitCondition::GetUnitTypeHash() const {
    return m_UnitTypeHash;
}

// Linux XP2 RVA 0x263d580
uint32 GameCore::Definition::BarbarianTribe_UnitCondition::GetReplacesUnitTypeHash() const {
    return m_ReplacesUnitTypeHash;
}

// Linux XP2 RVA 0x263d610
int32 GameCore::Definition::BarbarianTribe_UnitCondition::GetMaxPerTribe() const {
    return m_MaxPerTribe;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x21eacd0
void BarbarianTribe_UnitCondition::SetReplacesUnitType(const char * replacesUnitType) {
    if (replacesUnitType) m_ReplacesUnitType = replacesUnitType;
    else m_ReplacesUnitType.Clear();
    m_ReplacesUnitTypeHash = replacesUnitType ? GameCore::Utilities::MakeHash(replacesUnitType) : 0;
}

// Linux XP2 RVA 0x21ead50
void BarbarianTribe_UnitCondition::SetTribeType(const char * tribeType) {
    m_TribeType = tribeType ? tribeType : "";
    m_TribeTypeHash = tribeType ? GameCore::Utilities::MakeHash(tribeType) : 0;
}

// Linux XP2 RVA 0x21ead90
void BarbarianTribe_UnitCondition::SetUnitType(const char * unitType) {
    m_UnitType = unitType ? unitType : "";
    m_UnitTypeHash = unitType ? GameCore::Utilities::MakeHash(unitType) : 0;
}

// Linux XP2 RVA 0x231ade0
void BarbarianTribe_UnitCondition::ResolveProperties(::Database::IDatabaseQuery1 *) {}

// Linux XP2 RVA 0x263d550
const char * BarbarianTribe_UnitCondition::GetReplacesUnitType() const {
    return m_ReplacesUnitType ? m_ReplacesUnitType.Get().c_str() : nullptr;
}

// Linux XP2 RVA 0x2222cf0
BarbarianTribe_UnitCondition::BarbarianTribe_UnitCondition() = default;

// Linux XP2 RVA 0x2278ad0
// Linux XP2 RVA 0x2278b10
BarbarianTribe_UnitCondition::~BarbarianTribe_UnitCondition() = default;

} // namespace GameCore::Definition
