#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Strategy; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

namespace GameCore::Definition {

class StrategyCondition final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_ConditionFunctionHash;
    int32 m_ThresholdValue;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_ConditionFunction;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_StrategyType;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_StringValue;
    bool m_Disqualifier : 1;
    bool m_Exclusive : 1;
    bool m_Forbidden : 1;
    const GameCore::Definition::Strategy * m_StrategyReference;
public:
    // XP2 declaration 0x2270490
    StrategyCondition() = default;
    // XP2 declaration 0x2280900
    // XP2 declaration 0x2280940
    StrategyCondition(const GameCore::Definition::StrategyCondition &);
    StrategyCondition(GameCore::Definition::StrategyCondition &&);
    GameCore::Definition::StrategyCondition & operator=(const GameCore::Definition::StrategyCondition &);
    GameCore::Definition::StrategyCondition & operator=(GameCore::Definition::StrategyCondition &&);
    // XP2 declaration 0x23213d0
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x2270510
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x2309340
    void SetCollectionIndex(uint32 index);
    const char * GetConditionFunction() const;
    // XP2 declaration 0x21dd4b0
    uint32 GetConditionFunctionHash() const;
    // XP2 declaration 0x2218d70
    void SetConditionFunction(const char * conditionFunction);
    // XP2 declaration 0x21dd510
    bool IsDisqualifier() const;
    // XP2 declaration 0x2270520
    void SetIsDisqualifier(bool disqualifier);
    // XP2 declaration 0x21dd500
    bool IsExclusive() const;
    // XP2 declaration 0x2270530
    void SetIsExclusive(bool exclusive);
    // XP2 declaration 0x21dd520
    bool IsForbidden() const;
    // XP2 declaration 0x2270540
    void SetIsForbidden(bool forbidden);
    const char * GetStrategyType() const;
    // XP2 declaration 0x2218df0
    void SetStrategyType(const char * strategyType);
    // XP2 declaration 0x21dd4d0
    const char * GetStringValue() const;
    // XP2 declaration 0x2218e50
    void SetStringValue(const char * stringValue);
    // XP2 declaration 0x21dd4c0
    int32 GetThresholdValue() const;
    // XP2 declaration 0x2270550
    void SetThresholdValue(int32 thresholdValue);
    const GameCore::Definition::Strategy * GetStrategyReference() const;
    // XP2 declaration 0x2321e60
    void SetStrategyReference(const GameCore::Definition::Strategy * strategyReference);
    // XP2 declaration 0x231e7d0
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class StrategyCondition; }

namespace GameCore::Definition {

class StrategyConditionCollectionBuilder {
public:
    // XP2 declaration 0x2218eb0
    static GameCore::Definition::StrategyCondition * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2219040
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2219050
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
