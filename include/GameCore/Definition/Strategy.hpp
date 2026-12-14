#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/i_properties.hpp"
#include "GameCore/Definition/references.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {

class Strategy : public GameCore::Definition::IProperties {
public:
    // Linux XP2 RVA 0x2115100
    [[nodiscard]] std::int32_t GetDatabaseRowId() const { return m_DatabaseRowId; }
    // Linux XP2 RVA 0x226ffe0
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x20a0f70
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }
    // Linux XP2 RVA 0x2308550
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x21de2a0
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_StrategyTypeHash; }
    // Linux XP2 RVA 0x21dd460
    [[nodiscard]] std::int32_t GetNumConditionsNeeded() const { return m_NumConditionsNeeded; }
    // Linux XP2 RVA 0x226fff0
    void SetNumConditionsNeeded(std::int32_t numConditionsNeeded) { m_NumConditionsNeeded = numConditionsNeeded; }
    // Linux XP2 RVA 0x21dd470
    [[nodiscard]] const StrategyConditionReferenceCollection& GetConditionCollection() const { return m_ConditionCollection; }
    // Linux XP2 RVA 0x2321610
    void SetConditionCollection(StrategyConditionReferenceCollection&& conditionCollection) { m_ConditionCollection = std::move(conditionCollection); }
    // Linux XP2 RVA 0x21dd5a0
    [[nodiscard]] const Strategy_PriorityReferenceCollection& GetPriorityCollection() const { return m_PriorityCollection; }
    // Linux XP2 RVA 0x2321990
    void SetPriorityCollection(Strategy_PriorityReferenceCollection&& priorityCollection) { m_PriorityCollection = std::move(priorityCollection); }
    // Linux XP2 RVA 0x20a0f50
    [[nodiscard]] const Victory* GetVictoryReference() const { return m_VictoryReference; }
    // Linux XP2 RVA 0x2321ab0
    void SetVictoryReference(const Victory* victoryReference) { m_VictoryReference = victoryReference; }
    // Linux XP2 RVA 0x21dd540
    [[nodiscard]] const Strategy_YieldPriorityReferenceCollection& GetYieldCollection() const { return m_YieldCollection; }
    // Linux XP2 RVA 0x2321da0
    void SetYieldCollection(Strategy_YieldPriorityReferenceCollection&& yieldCollection) { m_YieldCollection = std::move(yieldCollection); }

    // XP2 declaration 0x21ddea0
    const char * GetStrategyType() const;
    // XP2 declaration 0x2218bc0
    void SetStrategyType(const char * strategyType);
    // XP2 declaration 0x2218c00
    void SetVictoryType(const char * victoryType);
    Strategy();
    virtual ~Strategy();
    // XP2 declaration 0x231e710
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231e740
    const char * GetTypeName() const;

private:
    // Offsets refer to Linux XP2. The simulator uses standard library value types.
    std::int32_t m_DatabaseRowId;  // 0x10
    std::uint32_t m_CollectionIndex;  // 0x14
    std::uint32_t m_StrategyTypeHash;  // 0x18
    std::int32_t m_NumConditionsNeeded;  // 0x1c
    std::string m_StrategyType;  // 0x20
    std::optional<std::string> m_VictoryType;  // 0x28
    StrategyConditionReferenceCollection m_ConditionCollection;  // 0x38
    Strategy_PriorityReferenceCollection m_PriorityCollection;  // 0x50
    const Victory* m_VictoryReference;  // 0x68
    Strategy_YieldPriorityReferenceCollection m_YieldCollection;  // 0x70
};

} // namespace GameCore::Definition
