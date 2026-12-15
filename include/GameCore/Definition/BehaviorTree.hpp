#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/IProperties.hpp"
#include "GameCore/Definition/References.hpp"

#include <string>

namespace GameCore::Definition {

class BehaviorTree : public GameCore::Definition::IProperties {
public:
    [[nodiscard]] std::int32_t GetDatabaseRowId() const;
    void SetDatabaseRowId(std::int32_t rowId);
    [[nodiscard]] std::uint32_t GetCollectionIndex() const;
    void SetCollectionIndex(std::uint32_t index);
    [[nodiscard]] std::uint32_t GetTreeNameHash() const;
    void SetTriggerCollection(TriggeredBehaviorTreeReferenceCollection&& triggerCollection);

    void SetTreeName(const char * treeName);
    BehaviorTree();
    virtual ~BehaviorTree();
    void ResolveProperties(Database::IDatabaseQuery1 * db);
    const char * GetTreeName() const;

    [[nodiscard]] const TriggeredBehaviorTreeReferenceCollection& trigger_collection() const;
private:
    // Offsets refer to Linux XP2. The simulator uses standard library value types.
    std::int32_t m_DatabaseRowId;  // 0x10
    std::uint32_t m_CollectionIndex;  // 0x14
    std::uint32_t m_TreeNameHash;  // 0x18
    std::string m_TreeName;  // 0x20
    TriggeredBehaviorTreeReferenceCollection m_TriggerCollection;  // 0x28
};

} // namespace GameCore::Definition
