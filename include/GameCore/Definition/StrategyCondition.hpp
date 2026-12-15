#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/IProperties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {

class StrategyCondition : public GameCore::Definition::IProperties {
public:
    [[nodiscard]] std::int32_t GetDatabaseRowId() const;
    void SetDatabaseRowId(std::int32_t rowId);
    void SetCollectionIndex(std::uint32_t index);
    [[nodiscard]] std::uint32_t GetConditionFunctionHash() const;
    [[nodiscard]] bool IsDisqualifier() const;
    void SetIsDisqualifier(bool disqualifier);
    [[nodiscard]] bool IsExclusive() const;
    void SetIsExclusive(bool exclusive);
    [[nodiscard]] bool IsForbidden() const;
    void SetIsForbidden(bool forbidden);
    [[nodiscard]] std::int32_t GetThresholdValue() const;
    void SetThresholdValue(std::int32_t thresholdValue);
    void SetStrategyReference(const Strategy* strategyReference);

    const char * GetStringValue() const;
    void SetConditionFunction(const char * conditionFunction);
    void SetStrategyType(const char * strategyType);
    void SetStringValue(const char * stringValue);
    StrategyCondition();
    virtual ~StrategyCondition();
    void ResolveProperties(Database::IDatabaseQuery1 * db);

    [[nodiscard]] const Strategy* strategy_reference() const;
private:
    // Offsets refer to Linux XP2. The simulator uses standard library value types.
    std::int32_t m_DatabaseRowId;  // 0x10
    std::uint32_t m_CollectionIndex;  // 0x14
    std::uint32_t m_ConditionFunctionHash;  // 0x18
    std::int32_t m_ThresholdValue;  // 0x1c
    std::optional<std::string> m_ConditionFunction;  // 0x20
    std::optional<std::string> m_StrategyType;  // 0x30
    std::optional<std::string> m_StringValue;  // 0x40
    bool m_Disqualifier;  // 0x50
    bool m_Exclusive;  // 0x50
    bool m_Forbidden;  // 0x50
    const Strategy* m_StrategyReference;  // 0x58
};

} // namespace GameCore::Definition
