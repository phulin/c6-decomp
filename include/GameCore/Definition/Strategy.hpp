#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/IProperties.hpp"
#include "GameCore/Definition/References.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {

class Strategy : public GameCore::Definition::IProperties {
public:
    [[nodiscard]] std::int32_t GetDatabaseRowId() const;
    void SetDatabaseRowId(std::int32_t rowId);
    [[nodiscard]] std::uint32_t GetCollectionIndex() const;
    void SetCollectionIndex(std::uint32_t index);
    [[nodiscard]] std::uint32_t GetTypeHash() const;
    [[nodiscard]] std::int32_t GetNumConditionsNeeded() const;
    void SetNumConditionsNeeded(std::int32_t numConditionsNeeded);
    [[nodiscard]] const StrategyConditionReferenceCollection& GetConditionCollection() const;
    void SetConditionCollection(StrategyConditionReferenceCollection&& conditionCollection);
    [[nodiscard]] const Strategy_PriorityReferenceCollection& GetPriorityCollection() const;
    void SetPriorityCollection(Strategy_PriorityReferenceCollection&& priorityCollection);
    [[nodiscard]] const Victory* GetVictoryReference() const;
    void SetVictoryReference(const Victory* victoryReference);
    [[nodiscard]] const Strategy_YieldPriorityReferenceCollection& GetYieldCollection() const;
    void SetYieldCollection(Strategy_YieldPriorityReferenceCollection&& yieldCollection);

    const char * GetStrategyType() const;
    void SetStrategyType(const char * strategyType);
    void SetVictoryType(const char * victoryType);
    Strategy();
    virtual ~Strategy();
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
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
