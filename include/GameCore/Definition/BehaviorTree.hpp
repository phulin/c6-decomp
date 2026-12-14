#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/i_properties.hpp"
#include "GameCore/Definition/references.hpp"

#include <string>

namespace GameCore::Definition {

class BehaviorTree : public GameCore::Definition::IProperties {
public:
    // Linux XP2 RVA 0x2283d30
    [[nodiscard]] std::int32_t GetDatabaseRowId() const { return m_DatabaseRowId; }
    // Linux XP2 RVA 0x2222de0
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x26e22a0
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }
    // Linux XP2 RVA 0x22ae560
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x26e38f0
    [[nodiscard]] std::uint32_t GetTreeNameHash() const { return m_TreeNameHash; }
    // Linux XP2 RVA 0x2283fb0
    void SetTriggerCollection(TriggeredBehaviorTreeReferenceCollection&& triggerCollection) { m_TriggerCollection = std::move(triggerCollection); }

    void SetTreeName(const char * treeName);
    BehaviorTree();
    virtual ~BehaviorTree();
    void ResolveProperties(Database::IDatabaseQuery1 * db);
    const char * GetTreeName() const;

    [[nodiscard]] const TriggeredBehaviorTreeReferenceCollection& trigger_collection() const { return m_TriggerCollection; }
private:
    // Offsets refer to Linux XP2. The simulator uses standard library value types.
    std::int32_t m_DatabaseRowId;  // 0x10
    std::uint32_t m_CollectionIndex;  // 0x14
    std::uint32_t m_TreeNameHash;  // 0x18
    std::string m_TreeName;  // 0x20
    TriggeredBehaviorTreeReferenceCollection m_TriggerCollection;  // 0x28
};

} // namespace GameCore::Definition
