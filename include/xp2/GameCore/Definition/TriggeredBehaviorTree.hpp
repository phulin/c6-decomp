#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class TriggeredBehaviorTree : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x2112140
    const GameCore::Definition::AiEvent * GetEventReference() const;
    // XP2 declaration 0x2112160
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x21124b0
    const char * GetTreeName() const;
    // XP2 declaration 0x21124c0
    const char * GetOperationName() const;
    // XP2 declaration 0x21124f0
    int32_t GetPriority() const;
    // XP2 declaration 0x221a4a0
    void SetAIEvent(const char * aIEvent);
    // XP2 declaration 0x221a4e0
    void SetOperationName(const char * operationName);
    // XP2 declaration 0x221a540
    void SetTreeName(const char * treeName);
    // XP2 declaration 0x221a560
    void SetTriggerType(const char * triggerType);
    // XP2 declaration 0x2272bb0
    TriggeredBehaviorTree();
    // XP2 declaration 0x2272c40
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x2272c50
    void SetPriority(int32_t priority);
    // XP2 declaration 0x2280fc0
    // XP2 declaration 0x2281000
    virtual ~TriggeredBehaviorTree();
    // XP2 declaration 0x230d320
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x230d850
    uint32_t GetTypeHash() const;
    // XP2 declaration 0x231eaf0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231eb20
    const char * GetTypeName() const;
    // XP2 declaration 0x2323700
    void SetEventReference(const GameCore::Definition::AiEvent * eventReference);
    // XP2 declaration 0x2323780
    void SetTreeReference(const GameCore::Definition::BehaviorTree * treeReference);
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    uint32_t m_AIEventHash;  // 0x18
    uint32_t m_TriggerTypeHash;  // 0x1c
    int32_t m_Priority;  // 0x20
    String::Basic m_AIEvent;  // 0x28
    String::Basic m_TreeName;  // 0x30
    String::Basic m_TriggerType;  // 0x38
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_OperationName;  // 0x40
    const GameCore::Definition::AiEvent * m_EventReference;  // 0x50
    const GameCore::Definition::BehaviorTree * m_TreeReference;  // 0x58
};

} // namespace xp2::GameCore::Definition
