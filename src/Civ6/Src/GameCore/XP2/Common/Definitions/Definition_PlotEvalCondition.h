#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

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

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class PlotEvalCondition; }

namespace GameCore::Definition {

class PlotEvalConditionCollectionBuilder {
public:
    // XP2 declaration 0x22051b0
    static GameCore::Definition::PlotEvalCondition * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2205300
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2205310
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
inline uint32 GameCore::Definition::PlotEvalCondition::GetCollectionIndex() const {
    return m_CollectionIndex;
}
inline int32 GameCore::Definition::PlotEvalCondition::GetPoorValue() const {
    return m_PoorValue;
}
inline int32 GameCore::Definition::PlotEvalCondition::GetGoodValue() const {
    return m_GoodValue;
}
inline void GameCore::Definition::PlotEvalCondition::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::PlotEvalCondition::SetGoodValue(int32 goodValue) {
    this->m_GoodValue = goodValue;
}
inline void GameCore::Definition::PlotEvalCondition::SetPoorValue(int32 poorValue) {
    this->m_PoorValue = poorValue;
}
inline void GameCore::Definition::PlotEvalCondition::SetValue(int32 value) {
    this->m_Value = value;
}
inline void GameCore::Definition::PlotEvalCondition::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::PlotEvalCondition::GetTypeHash() const {
    return m_ConditionTypeHash;
}
namespace GameCore::Definition {
inline const char * PlotEvalCondition::GetPoorTooltipString() const {
    return m_PoorTooltipString.IsValid() ? m_PoorTooltipString.Get().c_str() : nullptr;
}
}
namespace GameCore::Definition {
inline const char * PlotEvalCondition::GetGoodTooltipString() const {
    return m_GoodTooltipString.IsValid() ? m_GoodTooltipString.Get().c_str() : nullptr;
}
}

namespace GameCore::Definition {
inline void PlotEvalCondition::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline const char * PlotEvalCondition::GetTypeName() const {
    return m_ConditionType.c_str();
}
}

// Linux XP2 RVA 0x2113010
inline int32 GameCore::Definition::PlotEvalCondition::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
