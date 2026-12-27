#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "GameCore/Definition/DefinitionReferenceCollection.hpp"
#include "GameCore/Definition/IProperties.hpp"
#include "GameCore/Definition/TriggeredBehaviorTreeReferenceCollection.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "int32.hpp"
#include "uint32.hpp"

namespace GameCore::Definition {

class BehaviorTree final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_TreeNameHash;
    ::String::Basic m_TreeName;
    GameCore::Definition::TriggeredBehaviorTreeReferenceCollection m_TriggerCollection;
public:
    // XP2 declaration 0x2222d90
    BehaviorTree() = default;
    // XP2 declaration 0x2278b40
    // XP2 declaration 0x2278b70
    virtual ~BehaviorTree();
    BehaviorTree(const GameCore::Definition::BehaviorTree &);
    BehaviorTree(GameCore::Definition::BehaviorTree &&);
    GameCore::Definition::BehaviorTree & operator=(const GameCore::Definition::BehaviorTree &);
    GameCore::Definition::BehaviorTree & operator=(GameCore::Definition::BehaviorTree &&);
    // XP2 declaration 0x2283d30
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x2222de0
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x26e22a0
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22ae560
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x26e22b0
    const char * GetTreeName() const;
    // XP2 declaration 0x26e38f0
    uint32 GetTreeNameHash() const;
    // XP2 declaration 0x21eaef0
    void SetTreeName(const char * treeName);
    const GameCore::Definition::TriggeredBehaviorTreeReferenceCollection & GetTriggerCollection() const;
    // XP2 declaration 0x2283fb0
    void SetTriggerCollection(GameCore::Definition::TriggeredBehaviorTreeReferenceCollection && triggerCollection);
    // XP2 declaration 0x231ae60
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition
