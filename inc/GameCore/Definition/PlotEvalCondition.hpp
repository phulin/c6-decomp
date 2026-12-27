#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "GameCore/Definition/IProperties.hpp"
#include "GameCore/Optional.hpp"
#include "Platform/StaticHeapAllocator.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "int32.hpp"
#include "uint32.hpp"

namespace GameCore::Definition {

class PlotEvalCondition final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_ConditionTypeHash;
    int32 m_GoodValue;
    int32 m_PoorValue;
    int32 m_Value;
    ::String::Basic m_ConditionType;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_GoodTooltipString;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_PoorTooltipString;
public:
    // XP2 declaration 0x22415a0
    PlotEvalCondition() = default;
    // XP2 declaration 0x227e820
    // XP2 declaration 0x227e860
    virtual ~PlotEvalCondition();
    PlotEvalCondition(const GameCore::Definition::PlotEvalCondition &);
    PlotEvalCondition(GameCore::Definition::PlotEvalCondition &&);
    GameCore::Definition::PlotEvalCondition & operator=(const GameCore::Definition::PlotEvalCondition &);
    GameCore::Definition::PlotEvalCondition & operator=(GameCore::Definition::PlotEvalCondition &&);
    // XP2 declaration 0x2113010
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x2241620
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x2113000
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22ef000
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x22ef520
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231d440
    const char * GetTypeName() const;
    const char * GetConditionType() const;
    uint32 GetConditionTypeHash() const;
    // XP2 declaration 0x22050b0
    void SetConditionType(const char * conditionType);
    // XP2 declaration 0x2126cd0
    const char * GetGoodTooltipString() const;
    // XP2 declaration 0x22050f0
    void SetGoodTooltipString(const char * goodTooltipString);
    // XP2 declaration 0x2126cc0
    int32 GetGoodValue() const;
    // XP2 declaration 0x2241630
    void SetGoodValue(int32 goodValue);
    // XP2 declaration 0x2126b90
    const char * GetPoorTooltipString() const;
    // XP2 declaration 0x2205150
    void SetPoorTooltipString(const char * poorTooltipString);
    // XP2 declaration 0x2126bc0
    int32 GetPoorValue() const;
    // XP2 declaration 0x2241640
    void SetPoorValue(int32 poorValue);
    int32 GetValue() const;
    // XP2 declaration 0x2241650
    void SetValue(int32 value);
    // XP2 declaration 0x231d410
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition
