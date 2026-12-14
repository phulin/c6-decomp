#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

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
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    uint32_t m_ConditionTypeHash;  // 0x18
    int32_t m_GoodValue;  // 0x1c
    int32_t m_PoorValue;  // 0x20
    int32_t m_Value;  // 0x24
    String::Basic m_ConditionType;  // 0x28
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_GoodTooltipString;  // 0x30
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_PoorTooltipString;  // 0x40
};

} // namespace xp2::GameCore::Definition
