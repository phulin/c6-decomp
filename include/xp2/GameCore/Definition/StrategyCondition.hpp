#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class StrategyCondition : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x21dd4b0
    uint32_t GetConditionFunctionHash() const;
    // XP2 declaration 0x21dd4c0
    int32_t GetThresholdValue() const;
    // XP2 declaration 0x21dd4d0
    const char * GetStringValue() const;
    // XP2 declaration 0x21dd500
    bool IsExclusive() const;
    // XP2 declaration 0x21dd510
    bool IsDisqualifier() const;
    // XP2 declaration 0x21dd520
    bool IsForbidden() const;
    // XP2 declaration 0x2218d70
    void SetConditionFunction(const char * conditionFunction);
    // XP2 declaration 0x2218df0
    void SetStrategyType(const char * strategyType);
    // XP2 declaration 0x2218e50
    void SetStringValue(const char * stringValue);
    // XP2 declaration 0x2270490
    StrategyCondition();
    // XP2 declaration 0x2270510
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x2270520
    void SetIsDisqualifier(bool disqualifier);
    // XP2 declaration 0x2270530
    void SetIsExclusive(bool exclusive);
    // XP2 declaration 0x2270540
    void SetIsForbidden(bool forbidden);
    // XP2 declaration 0x2270550
    void SetThresholdValue(int32_t thresholdValue);
    // XP2 declaration 0x2280900
    // XP2 declaration 0x2280940
    virtual ~StrategyCondition();
    // XP2 declaration 0x2309340
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231e7d0
    void ResolveProperties(Database::IDatabaseQuery1 * db);
    // XP2 declaration 0x23213d0
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x2321e60
    void SetStrategyReference(const GameCore::Definition::Strategy * strategyReference);
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    uint32_t m_ConditionFunctionHash;  // 0x18
    int32_t m_ThresholdValue;  // 0x1c
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_ConditionFunction;  // 0x20
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_StrategyType;  // 0x30
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_StringValue;  // 0x40
    bool m_Disqualifier;  // 0x50
    bool m_Exclusive;  // 0x50
    bool m_Forbidden;  // 0x50
    const GameCore::Definition::Strategy * m_StrategyReference;  // 0x58
};

} // namespace xp2::GameCore::Definition
