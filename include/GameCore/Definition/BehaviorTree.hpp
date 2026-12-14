#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/i_properties.hpp"
#include "GameCore/Definition/references.hpp"

#include <string>

namespace GameCore::Definition {

class BehaviorTree : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x21eaef0
    void SetTreeName(const char * treeName);
    // XP2 declaration 0x2222d90
    BehaviorTree();
    // XP2 declaration 0x2222de0
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x2278b40
    // XP2 declaration 0x2278b70
    virtual ~BehaviorTree();
    // XP2 declaration 0x2283d30
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x2283fb0
    void SetTriggerCollection(GameCore::Definition::TriggeredBehaviorTreeReferenceCollection && triggerCollection);
    // XP2 declaration 0x22ae560
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231ae60
    void ResolveProperties(Database::IDatabaseQuery1 * db);
    // XP2 declaration 0x26e22a0
    uint32_t GetCollectionIndex() const;
    // XP2 declaration 0x26e22b0
    const char * GetTreeName() const;
    // XP2 declaration 0x26e38f0
    uint32_t GetTreeNameHash() const;

private:
    // Offsets refer to Linux XP2. The simulator uses standard library value types.
    std::int32_t m_DatabaseRowId;  // 0x10
    std::uint32_t m_CollectionIndex;  // 0x14
    std::uint32_t m_TreeNameHash;  // 0x18
    std::string m_TreeName;  // 0x20
    TriggeredBehaviorTreeReferenceCollection m_TriggerCollection;  // 0x28
};

} // namespace GameCore::Definition
