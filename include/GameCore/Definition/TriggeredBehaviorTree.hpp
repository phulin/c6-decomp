#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/IProperties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {

class TriggeredBehaviorTree : public GameCore::Definition::IProperties {
public:
    [[nodiscard]] std::int32_t GetDatabaseRowId() const;
    void SetDatabaseRowId(std::int32_t rowId);
    void SetCollectionIndex(std::uint32_t index);
    [[nodiscard]] std::uint32_t GetTypeHash() const;
    [[nodiscard]] std::int32_t GetPriority() const;
    void SetPriority(std::int32_t priority);
    [[nodiscard]] const AiEvent* GetEventReference() const;
    void SetEventReference(const AiEvent* eventReference);
    void SetTreeReference(const BehaviorTree* treeReference);

    const char * GetTreeName() const;
    const char * GetOperationName() const;
    void SetAIEvent(const char * aIEvent);
    void SetOperationName(const char * operationName);
    void SetTreeName(const char * treeName);
    void SetTriggerType(const char * triggerType);
    TriggeredBehaviorTree();
    virtual ~TriggeredBehaviorTree();
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    const char * GetTypeName() const;

    [[nodiscard]] const BehaviorTree* tree_reference() const;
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
