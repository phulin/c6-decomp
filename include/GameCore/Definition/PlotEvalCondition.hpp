#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {

class PlotEvalCondition : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x2113000
    uint32_t GetCollectionIndex() const;
    // XP2 declaration 0x2113010
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x2126b90
    const char * GetPoorTooltipString() const;
    // XP2 declaration 0x2126bc0
    int32_t GetPoorValue() const;
    // XP2 declaration 0x2126cc0
    int32_t GetGoodValue() const;
    // XP2 declaration 0x2126cd0
    const char * GetGoodTooltipString() const;
    // XP2 declaration 0x22050b0
    void SetConditionType(const char * conditionType);
    // XP2 declaration 0x22050f0
    void SetGoodTooltipString(const char * goodTooltipString);
    // XP2 declaration 0x2205150
    void SetPoorTooltipString(const char * poorTooltipString);
    // XP2 declaration 0x22415a0
    PlotEvalCondition();
    // XP2 declaration 0x2241620
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x2241630
    void SetGoodValue(int32_t goodValue);
    // XP2 declaration 0x2241640
    void SetPoorValue(int32_t poorValue);
    // XP2 declaration 0x2241650
    void SetValue(int32_t value);
    // XP2 declaration 0x227e820
    // XP2 declaration 0x227e860
    virtual ~PlotEvalCondition();
    // XP2 declaration 0x22ef000
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x22ef520
    uint32_t GetTypeHash() const;
    // XP2 declaration 0x231d410
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231d440
    const char * GetTypeName() const;

private:
    // Offsets refer to Linux XP2. The simulator uses standard library value types.
    std::int32_t m_DatabaseRowId;  // 0x10
    std::uint32_t m_CollectionIndex;  // 0x14
    std::uint32_t m_ConditionTypeHash;  // 0x18
    std::int32_t m_GoodValue;  // 0x1c
    std::int32_t m_PoorValue;  // 0x20
    std::int32_t m_Value;  // 0x24
    std::string m_ConditionType;  // 0x28
    std::optional<std::string> m_GoodTooltipString;  // 0x30
    std::optional<std::string> m_PoorTooltipString;  // 0x40
};

} // namespace GameCore::Definition
