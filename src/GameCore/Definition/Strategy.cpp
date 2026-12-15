#include "GameCore/Definition/Strategy.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21ddea0
const char* Strategy::GetStrategyType() const {
    return m_StrategyType.c_str();
}

// Linux XP2 RVA 0x2218bc0
void Strategy::SetStrategyType(const char* strategyType) {
    m_StrategyType = strategyType ? strategyType : "";
    m_StrategyTypeHash = strategyType ? GameCore::Utilities::MakeHash(strategyType) : 0;
}

// Linux XP2 RVA 0x2218c00
void Strategy::SetVictoryType(const char* victoryType) {
    if (victoryType) m_VictoryType = victoryType;
    else m_VictoryType.reset();
}

// Linux XP2 RVA 0x226ff60
Strategy::Strategy() = default;

// Linux XP2 RVA 0x2280800
// Linux XP2 RVA 0x2280850
Strategy::~Strategy() = default;

// Linux XP2 RVA 0x231e710
void Strategy::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231e740
const char* Strategy::GetTypeName() const {
    return m_StrategyType.c_str();
}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x2115100
    [[nodiscard]] std::int32_t Strategy::GetDatabaseRowId() const { return m_DatabaseRowId; }

    // Linux XP2 RVA 0x226ffe0
    void Strategy::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x20a0f70
    [[nodiscard]] std::uint32_t Strategy::GetCollectionIndex() const { return m_CollectionIndex; }

    // Linux XP2 RVA 0x2308550
    void Strategy::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x21de2a0
    [[nodiscard]] std::uint32_t Strategy::GetTypeHash() const { return m_StrategyTypeHash; }

    // Linux XP2 RVA 0x21dd460
    [[nodiscard]] std::int32_t Strategy::GetNumConditionsNeeded() const { return m_NumConditionsNeeded; }

    // Linux XP2 RVA 0x226fff0
    void Strategy::SetNumConditionsNeeded(std::int32_t numConditionsNeeded) { m_NumConditionsNeeded = numConditionsNeeded; }

    // Linux XP2 RVA 0x21dd470
    [[nodiscard]] const StrategyConditionReferenceCollection& Strategy::GetConditionCollection() const { return m_ConditionCollection; }

    // Linux XP2 RVA 0x2321610
    void Strategy::SetConditionCollection(StrategyConditionReferenceCollection&& conditionCollection) { m_ConditionCollection = std::move(conditionCollection); }

    // Linux XP2 RVA 0x21dd5a0
    [[nodiscard]] const Strategy_PriorityReferenceCollection& Strategy::GetPriorityCollection() const { return m_PriorityCollection; }

    // Linux XP2 RVA 0x2321990
    void Strategy::SetPriorityCollection(Strategy_PriorityReferenceCollection&& priorityCollection) { m_PriorityCollection = std::move(priorityCollection); }

    // Linux XP2 RVA 0x20a0f50
    [[nodiscard]] const Victory* Strategy::GetVictoryReference() const { return m_VictoryReference; }

    // Linux XP2 RVA 0x2321ab0
    void Strategy::SetVictoryReference(const Victory* victoryReference) { m_VictoryReference = victoryReference; }

    // Linux XP2 RVA 0x21dd540
    [[nodiscard]] const Strategy_YieldPriorityReferenceCollection& Strategy::GetYieldCollection() const { return m_YieldCollection; }

    // Linux XP2 RVA 0x2321da0
    void Strategy::SetYieldCollection(Strategy_YieldPriorityReferenceCollection&& yieldCollection) { m_YieldCollection = std::move(yieldCollection); }

}
