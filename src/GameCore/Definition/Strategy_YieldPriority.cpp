#include "GameCore/Definition/Strategy_YieldPriority.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2219160
void Strategy_YieldPriority::SetPseudoYieldType(const char* pseudoYieldType) {
    if (pseudoYieldType) m_PseudoYieldType = pseudoYieldType;
    else m_PseudoYieldType.reset();
}

// Linux XP2 RVA 0x22191c0
void Strategy_YieldPriority::SetStrategyType(const char* strategyType) {
    if (strategyType) m_StrategyType = strategyType;
    else m_StrategyType.reset();
}

// Linux XP2 RVA 0x2219220
void Strategy_YieldPriority::SetYieldType(const char* yieldType) {
    if (yieldType) m_YieldType = yieldType;
    else m_YieldType.reset();
}

// Linux XP2 RVA 0x22706d0
Strategy_YieldPriority::Strategy_YieldPriority() = default;

// Linux XP2 RVA 0x22809b0
// Linux XP2 RVA 0x22809f0
Strategy_YieldPriority::~Strategy_YieldPriority() = default;

// Linux XP2 RVA 0x231e7a0
void Strategy_YieldPriority::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x2321b60
    [[nodiscard]] std::int32_t Strategy_YieldPriority::GetDatabaseRowId() const { return m_DatabaseRowId; }

    // Linux XP2 RVA 0x2270750
    void Strategy_YieldPriority::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x2309040
    void Strategy_YieldPriority::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x21dd580
    [[nodiscard]] std::int32_t Strategy_YieldPriority::GetPercentageDelta() const { return m_PercentageDelta; }

    // Linux XP2 RVA 0x2270760
    void Strategy_YieldPriority::SetPercentageDelta(std::int32_t percentageDelta) { m_PercentageDelta = percentageDelta; }

    // Linux XP2 RVA 0x21dd590
    [[nodiscard]] const PseudoYield* Strategy_YieldPriority::GetPseudoYieldReference() const { return m_PseudoYieldReference; }

    // Linux XP2 RVA 0x2321e90
    void Strategy_YieldPriority::SetPseudoYieldReference(const PseudoYield* pseudoYieldReference) { m_PseudoYieldReference = pseudoYieldReference; }

    // Linux XP2 RVA 0x21dd570
    [[nodiscard]] const Yield* Strategy_YieldPriority::GetYieldReference() const { return m_YieldReference; }

    // Linux XP2 RVA 0x2321ec0
    void Strategy_YieldPriority::SetYieldReference(const Yield* yieldReference) { m_YieldReference = yieldReference; }

}
