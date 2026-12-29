#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class AiEvent; }
namespace GameCore::Definition { class BehaviorTree; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Definition {

class TriggeredBehaviorTree final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_AIEventHash;
    uint32 m_TriggerTypeHash;
    int32 m_Priority;
    ::String::Basic m_AIEvent;
    ::String::Basic m_TreeName;
    ::String::Basic m_TriggerType;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_OperationName;
    const GameCore::Definition::AiEvent * m_EventReference;
    const GameCore::Definition::BehaviorTree * m_TreeReference;
public:
    // XP2 declaration 0x2272bb0
    TriggeredBehaviorTree() = default;
    // XP2 declaration 0x2280fc0
    // XP2 declaration 0x2281000
    TriggeredBehaviorTree(const GameCore::Definition::TriggeredBehaviorTree &);
    TriggeredBehaviorTree(GameCore::Definition::TriggeredBehaviorTree &&);
    GameCore::Definition::TriggeredBehaviorTree & operator=(const GameCore::Definition::TriggeredBehaviorTree &);
    GameCore::Definition::TriggeredBehaviorTree & operator=(GameCore::Definition::TriggeredBehaviorTree &&);
    // XP2 declaration 0x2112160
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x2272c40
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x230d320
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x230d850
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231eb20
    const char * GetTypeName() const;
    const char * GetAIEvent() const;
    uint32 GetAIEventHash() const;
    // XP2 declaration 0x221a4a0
    void SetAIEvent(const char * aIEvent);
    // XP2 declaration 0x21124c0
    const char * GetOperationName() const;
    // XP2 declaration 0x221a4e0
    void SetOperationName(const char * operationName);
    // XP2 declaration 0x21124f0
    int32 GetPriority() const;
    // XP2 declaration 0x2272c50
    void SetPriority(int32 priority);
    // XP2 declaration 0x21124b0
    const char * GetTreeName() const;
    // XP2 declaration 0x221a540
    void SetTreeName(const char * treeName);
    const char * GetTriggerType() const;
    uint32 GetTriggerTypeHash() const;
    // XP2 declaration 0x221a560
    void SetTriggerType(const char * triggerType);
    // XP2 declaration 0x2112140
    const GameCore::Definition::AiEvent * GetEventReference() const;
    // XP2 declaration 0x2323700
    void SetEventReference(const GameCore::Definition::AiEvent * eventReference);
    const GameCore::Definition::BehaviorTree * GetTreeReference() const;
    // XP2 declaration 0x2323780
    void SetTreeReference(const GameCore::Definition::BehaviorTree * treeReference);
    // XP2 declaration 0x231eaf0
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class TriggeredBehaviorTree; }

namespace GameCore::Definition {

class TriggeredBehaviorTreeCollectionBuilder {
public:
    // XP2 declaration 0x221a5a0
    static GameCore::Definition::TriggeredBehaviorTree * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x221a6c0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x221a6d0
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#include "CivTech/Libs/Database/include/Database_Interfaces.h"
inline int32 GameCore::Definition::TriggeredBehaviorTree::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline int32 GameCore::Definition::TriggeredBehaviorTree::GetPriority() const {
    return m_Priority;
}
inline void GameCore::Definition::TriggeredBehaviorTree::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::TriggeredBehaviorTree::SetPriority(int32 priority) {
    this->m_Priority = priority;
}
inline void GameCore::Definition::TriggeredBehaviorTree::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::TriggeredBehaviorTree::GetTypeHash() const {
    return m_TriggerTypeHash;
}
namespace GameCore::Definition {
inline const GameCore::Definition::AiEvent * TriggeredBehaviorTree::GetEventReference() const { return m_EventReference; }
}
namespace GameCore::Definition {
inline const char * TriggeredBehaviorTree::GetTreeName() const {
    return m_TreeName.c_str();
}
}
namespace GameCore::Definition {
inline const char * TriggeredBehaviorTree::GetOperationName() const {
    return m_OperationName.IsValid() ? m_OperationName.Get().c_str() : nullptr;
}
}

namespace GameCore::Definition {
inline void TriggeredBehaviorTree::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline void TriggeredBehaviorTree::SetEventReference(const GameCore::Definition::AiEvent * eventReference) { m_EventReference = eventReference; }
}
namespace GameCore::Definition {
inline void TriggeredBehaviorTree::SetTreeReference(const GameCore::Definition::BehaviorTree * treeReference) { m_TreeReference = treeReference; }
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x231eb20
inline const char * TriggeredBehaviorTree::GetTypeName() const {
    return m_TriggerType.c_str();
}

} // namespace GameCore::Definition

namespace Database { class IDatabaseConnection1; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

namespace GameCore::Definition {

// XP2 declaration 0x2211df0
void ResolveReferences_TriggeredBehaviorTreeEventReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::TriggeredBehaviorTreeCollection & triggeredBehaviorTree, const GameCore::Definition::AiEventCollection & aiEventDefinitions);
// XP2 declaration 0x2211e00
void ResolveReferences_TriggeredBehaviorTreeTreeReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::TriggeredBehaviorTreeCollection & triggeredBehaviorTree, const GameCore::Definition::BehaviorTreeCollection & behaviorTreeDefinitions);

} // namespace GameCore::Definition
