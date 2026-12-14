#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {

class StrategyCondition : public GameCore::Definition::IProperties {
public:
    // Linux XP2 RVA 0x23213d0
    [[nodiscard]] std::int32_t GetDatabaseRowId() const { return m_DatabaseRowId; }
    // Linux XP2 RVA 0x2270510
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x2309340
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x21dd4b0
    [[nodiscard]] std::uint32_t GetConditionFunctionHash() const { return m_ConditionFunctionHash; }
    // Linux XP2 RVA 0x21dd510
    [[nodiscard]] bool IsDisqualifier() const { return m_Disqualifier; }
    // Linux XP2 RVA 0x2270520
    void SetIsDisqualifier(bool disqualifier) { m_Disqualifier = disqualifier; }
    // Linux XP2 RVA 0x21dd500
    [[nodiscard]] bool IsExclusive() const { return m_Exclusive; }
    // Linux XP2 RVA 0x2270530
    void SetIsExclusive(bool exclusive) { m_Exclusive = exclusive; }
    // Linux XP2 RVA 0x21dd520
    [[nodiscard]] bool IsForbidden() const { return m_Forbidden; }
    // Linux XP2 RVA 0x2270540
    void SetIsForbidden(bool forbidden) { m_Forbidden = forbidden; }
    // Linux XP2 RVA 0x21dd4c0
    [[nodiscard]] std::int32_t GetThresholdValue() const { return m_ThresholdValue; }
    // Linux XP2 RVA 0x2270550
    void SetThresholdValue(std::int32_t thresholdValue) { m_ThresholdValue = thresholdValue; }
    // Linux XP2 RVA 0x2321e60
    void SetStrategyReference(const Strategy* strategyReference) { m_StrategyReference = strategyReference; }

    // XP2 declaration 0x21dd4d0
    const char * GetStringValue() const;
    // XP2 declaration 0x2218d70
    void SetConditionFunction(const char * conditionFunction);
    // XP2 declaration 0x2218df0
    void SetStrategyType(const char * strategyType);
    // XP2 declaration 0x2218e50
    void SetStringValue(const char * stringValue);
    StrategyCondition();
    virtual ~StrategyCondition();
    // XP2 declaration 0x231e7d0
    void ResolveProperties(Database::IDatabaseQuery1 * db);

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
