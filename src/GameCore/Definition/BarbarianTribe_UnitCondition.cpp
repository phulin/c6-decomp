#include "GameCore/Definition/BarbarianTribe_UnitCondition.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21eacd0
void BarbarianTribe_UnitCondition::SetReplacesUnitType(const char* replacesUnitType) {
    if (replacesUnitType) m_ReplacesUnitType = replacesUnitType;
    else m_ReplacesUnitType.reset();
    m_ReplacesUnitTypeHash = replacesUnitType ? GameCore::Utilities::MakeHash(replacesUnitType) : 0;
}

// Linux XP2 RVA 0x21ead50
void BarbarianTribe_UnitCondition::SetTribeType(const char* tribeType) {
    m_TribeType = tribeType ? tribeType : "";
    m_TribeTypeHash = tribeType ? GameCore::Utilities::MakeHash(tribeType) : 0;
}

// Linux XP2 RVA 0x21ead90
void BarbarianTribe_UnitCondition::SetUnitType(const char* unitType) {
    m_UnitType = unitType ? unitType : "";
    m_UnitTypeHash = unitType ? GameCore::Utilities::MakeHash(unitType) : 0;
}

// Linux XP2 RVA 0x2222cf0
BarbarianTribe_UnitCondition::BarbarianTribe_UnitCondition() = default;

// Linux XP2 RVA 0x2278ad0
// Linux XP2 RVA 0x2278b10
BarbarianTribe_UnitCondition::~BarbarianTribe_UnitCondition() = default;

// Linux XP2 RVA 0x231ade0
void BarbarianTribe_UnitCondition::ResolveProperties(Database::IDatabaseQuery1*) {}

// Linux XP2 RVA 0x263d550
const char* BarbarianTribe_UnitCondition::GetReplacesUnitType() const {
    return m_ReplacesUnitType ? m_ReplacesUnitType->c_str() : nullptr;
}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x2222d70
    void BarbarianTribe_UnitCondition::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22ad730
    void BarbarianTribe_UnitCondition::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x263d610
    [[nodiscard]] std::int32_t BarbarianTribe_UnitCondition::GetMaxPerTribe() const { return m_MaxPerTribe; }

    // Linux XP2 RVA 0x2222d80
    void BarbarianTribe_UnitCondition::SetMaxPerTribe(std::int32_t maxPerTribe) { m_MaxPerTribe = maxPerTribe; }

    // Linux XP2 RVA 0x263d580
    [[nodiscard]] std::uint32_t BarbarianTribe_UnitCondition::GetReplacesUnitTypeHash() const { return m_ReplacesUnitTypeHash; }

    // Linux XP2 RVA 0x263d530
    [[nodiscard]] std::uint32_t BarbarianTribe_UnitCondition::GetTribeTypeHash() const { return m_TribeTypeHash; }

    // Linux XP2 RVA 0x263d540
    [[nodiscard]] std::uint32_t BarbarianTribe_UnitCondition::GetUnitTypeHash() const { return m_UnitTypeHash; }

}
