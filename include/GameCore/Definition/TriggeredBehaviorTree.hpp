#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {

class TriggeredBehaviorTree : public GameCore::Definition::IProperties {
public:
    // Linux XP2 RVA 0x2112160
    [[nodiscard]] std::int32_t GetDatabaseRowId() const { return m_DatabaseRowId; }
    // Linux XP2 RVA 0x2272c40
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x230d320
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x230d850
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_TriggerTypeHash; }
    // Linux XP2 RVA 0x21124f0
    [[nodiscard]] std::int32_t GetPriority() const { return m_Priority; }
    // Linux XP2 RVA 0x2272c50
    void SetPriority(std::int32_t priority) { m_Priority = priority; }
    // Linux XP2 RVA 0x2112140
    [[nodiscard]] const AiEvent* GetEventReference() const { return m_EventReference; }
    // Linux XP2 RVA 0x2323700
    void SetEventReference(const AiEvent* eventReference) { m_EventReference = eventReference; }
    // Linux XP2 RVA 0x2323780
    void SetTreeReference(const BehaviorTree* treeReference) { m_TreeReference = treeReference; }

    // XP2 declaration 0x21124b0
    const char * GetTreeName() const;
    // XP2 declaration 0x21124c0
    const char * GetOperationName() const;
    // XP2 declaration 0x221a4a0
    void SetAIEvent(const char * aIEvent);
    // XP2 declaration 0x221a4e0
    void SetOperationName(const char * operationName);
    // XP2 declaration 0x221a540
    void SetTreeName(const char * treeName);
    // XP2 declaration 0x221a560
    void SetTriggerType(const char * triggerType);
    TriggeredBehaviorTree();
    virtual ~TriggeredBehaviorTree();
    // XP2 declaration 0x231eaf0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231eb20
    const char * GetTypeName() const;

private:
    // Offsets refer to Linux XP2. The simulator uses standard library value types.
    std::int32_t m_DatabaseRowId;  // 0x10
    std::uint32_t m_CollectionIndex;  // 0x14
    std::uint32_t m_AIEventHash;  // 0x18
    std::uint32_t m_TriggerTypeHash;  // 0x1c
    std::int32_t m_Priority;  // 0x20
    std::string m_AIEvent;  // 0x28
    std::string m_TreeName;  // 0x30
    std::string m_TriggerType;  // 0x38
    std::optional<std::string> m_OperationName;  // 0x40
    const AiEvent* m_EventReference;  // 0x50
    const BehaviorTree* m_TreeReference;  // 0x58
};

} // namespace GameCore::Definition
