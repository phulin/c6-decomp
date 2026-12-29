#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Victory; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Definition {

class Strategy final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_StrategyTypeHash;
    int32 m_NumConditionsNeeded;
    ::String::Basic m_StrategyType;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_VictoryType;
    GameCore::Definition::StrategyConditionReferenceCollection m_ConditionCollection;
    GameCore::Definition::Strategy_PriorityReferenceCollection m_PriorityCollection;
    const GameCore::Definition::Victory * m_VictoryReference;
    GameCore::Definition::Strategy_YieldPriorityReferenceCollection m_YieldCollection;
public:
    // XP2 declaration 0x226ff60
    Strategy() = default;
    // XP2 declaration 0x2280800
    // XP2 declaration 0x2280850
    Strategy(const GameCore::Definition::Strategy &);
    Strategy(GameCore::Definition::Strategy &&);
    GameCore::Definition::Strategy & operator=(const GameCore::Definition::Strategy &);
    GameCore::Definition::Strategy & operator=(GameCore::Definition::Strategy &&);
    // XP2 declaration 0x2115100
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x226ffe0
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x20a0f70
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x2308550
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x21de2a0
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231e740
    const char * GetTypeName() const;
    // XP2 declaration 0x21dd460
    int32 GetNumConditionsNeeded() const;
    // XP2 declaration 0x226fff0
    void SetNumConditionsNeeded(int32 numConditionsNeeded);
    // XP2 declaration 0x21ddea0
    const char * GetStrategyType() const;
    uint32 GetStrategyTypeHash() const;
    // XP2 declaration 0x2218bc0
    void SetStrategyType(const char * strategyType);
    const char * GetVictoryType() const;
    // XP2 declaration 0x2218c00
    void SetVictoryType(const char * victoryType);
    // XP2 declaration 0x21dd470
    const GameCore::Definition::StrategyConditionReferenceCollection & GetConditionCollection() const;
    // XP2 declaration 0x2321610
    void SetConditionCollection(GameCore::Definition::StrategyConditionReferenceCollection && conditionCollection);
    // XP2 declaration 0x21dd5a0
    const GameCore::Definition::Strategy_PriorityReferenceCollection & GetPriorityCollection() const;
    // XP2 declaration 0x2321990
    void SetPriorityCollection(GameCore::Definition::Strategy_PriorityReferenceCollection && priorityCollection);
    // XP2 declaration 0x20a0f50
    const GameCore::Definition::Victory * GetVictoryReference() const;
    // XP2 declaration 0x2321ab0
    void SetVictoryReference(const GameCore::Definition::Victory * victoryReference);
    // XP2 declaration 0x21dd540
    const GameCore::Definition::Strategy_YieldPriorityReferenceCollection & GetYieldCollection() const;
    // XP2 declaration 0x2321da0
    void SetYieldCollection(GameCore::Definition::Strategy_YieldPriorityReferenceCollection && yieldCollection);
    // XP2 declaration 0x231e710
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Strategy; }

namespace GameCore::Definition {

class StrategyCollectionBuilder {
public:
    // XP2 declaration 0x2218c60
    static GameCore::Definition::Strategy * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2218d50
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2218d60
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#include "CivTech/Libs/Database/include/Database_Interfaces.h"
inline uint32 GameCore::Definition::Strategy::GetCollectionIndex() const {
    return m_CollectionIndex;
}
inline int32 GameCore::Definition::Strategy::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline int32 GameCore::Definition::Strategy::GetNumConditionsNeeded() const {
    return m_NumConditionsNeeded;
}
inline uint32 GameCore::Definition::Strategy::GetTypeHash() const {
    return m_StrategyTypeHash;
}
inline void GameCore::Definition::Strategy::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::Strategy::SetNumConditionsNeeded(int32 numConditionsNeeded) {
    this->m_NumConditionsNeeded = numConditionsNeeded;
}
inline void GameCore::Definition::Strategy::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
namespace GameCore::Definition {
inline const GameCore::Definition::Victory * Strategy::GetVictoryReference() const { return m_VictoryReference; }
}
namespace GameCore::Definition {
inline const char * Strategy::GetStrategyType() const {
    return m_StrategyType.c_str();
}
}

namespace GameCore::Definition {
inline void Strategy::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline void Strategy::SetVictoryReference(const GameCore::Definition::Victory * victoryReference) { m_VictoryReference = victoryReference; }
}
namespace GameCore::Definition {
inline const StrategyConditionReferenceCollection & Strategy::GetConditionCollection() const {
    return m_ConditionCollection;
}
}
namespace GameCore::Definition {
inline void Strategy::SetConditionCollection(StrategyConditionReferenceCollection && conditionCollection) {
    m_ConditionCollection = std::move(conditionCollection);
}
}
namespace GameCore::Definition {
inline const Strategy_PriorityReferenceCollection & Strategy::GetPriorityCollection() const {
    return m_PriorityCollection;
}
}
namespace GameCore::Definition {
inline void Strategy::SetPriorityCollection(Strategy_PriorityReferenceCollection && priorityCollection) {
    m_PriorityCollection = std::move(priorityCollection);
}
}
namespace GameCore::Definition {
inline const Strategy_YieldPriorityReferenceCollection & Strategy::GetYieldCollection() const {
    return m_YieldCollection;
}
}
namespace GameCore::Definition {
inline void Strategy::SetYieldCollection(Strategy_YieldPriorityReferenceCollection && yieldCollection) {
    m_YieldCollection = std::move(yieldCollection);
}
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x231e740
inline const char * Strategy::GetTypeName() const {
    return m_StrategyType.c_str();
}

} // namespace GameCore::Definition

namespace Database { class IDatabaseConnection1; }

namespace GameCore::Definition {

// XP2 declaration 0x2211c00
void ResolveReferences_StrategyConditionCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::StrategyCollection & strategy, const GameCore::Definition::StrategyConditionCollection & strategyConditionDefinitions);
// XP2 declaration 0x2211c10
void ResolveReferences_StrategyPriorityCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::StrategyCollection & strategy, const GameCore::Definition::Strategy_PriorityCollection & strategy_PriorityDefinitions);
// XP2 declaration 0x2211c20
void ResolveReferences_StrategyVictoryReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::StrategyCollection & strategy, const GameCore::Definition::VictoryCollection & victoryDefinitions);
// XP2 declaration 0x2211c30
void ResolveReferences_StrategyYieldCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::StrategyCollection & strategy, const GameCore::Definition::Strategy_YieldPriorityCollection & strategy_YieldPriorityDefinitions);

} // namespace GameCore::Definition
