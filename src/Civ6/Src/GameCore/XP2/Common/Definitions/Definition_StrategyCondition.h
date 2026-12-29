#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Strategy; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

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

#include "CivTech/Libs/Database/include/Database_Interfaces.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Strategy.h"
inline uint32 GameCore::Definition::StrategyCondition::GetConditionFunctionHash() const {
    return m_ConditionFunctionHash;
}
inline int32 GameCore::Definition::StrategyCondition::GetThresholdValue() const {
    return m_ThresholdValue;
}
inline bool GameCore::Definition::StrategyCondition::IsExclusive() const {
    return m_Exclusive;
}
inline bool GameCore::Definition::StrategyCondition::IsDisqualifier() const {
    return m_Disqualifier;
}
inline bool GameCore::Definition::StrategyCondition::IsForbidden() const {
    return m_Forbidden;
}
inline void GameCore::Definition::StrategyCondition::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::StrategyCondition::SetIsDisqualifier(bool disqualifier) {
    this->m_Disqualifier = disqualifier;
}
inline void GameCore::Definition::StrategyCondition::SetIsExclusive(bool exclusive) {
    this->m_Exclusive = exclusive;
}
inline void GameCore::Definition::StrategyCondition::SetIsForbidden(bool forbidden) {
    this->m_Forbidden = forbidden;
}
inline void GameCore::Definition::StrategyCondition::SetThresholdValue(int32 thresholdValue) {
    this->m_ThresholdValue = thresholdValue;
}
inline void GameCore::Definition::StrategyCondition::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline int32 GameCore::Definition::StrategyCondition::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
namespace GameCore::Definition {
inline const char * StrategyCondition::GetStringValue() const {
    return m_StringValue.IsValid() ? m_StringValue.Get().c_str() : nullptr;
}
}
namespace GameCore::Definition {
inline void StrategyCondition::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
inline void StrategyCondition::SetStrategyReference(const GameCore::Definition::Strategy * strategyReference) { m_StrategyReference = strategyReference; }
}
namespace GameCore::Definition {
}

namespace Database { class IDatabaseConnection1; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

namespace GameCore::Definition {

// XP2 declaration 0x2211c60
void ResolveReferences_StrategyConditionStrategyReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::StrategyConditionCollection & strategyCondition, const GameCore::Definition::StrategyCollection & strategyDefinitions);

} // namespace GameCore::Definition
