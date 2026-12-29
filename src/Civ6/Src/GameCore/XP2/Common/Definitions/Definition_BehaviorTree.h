#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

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

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class BehaviorTree; }

namespace GameCore::Definition {

class BehaviorTreeCollectionBuilder {
public:
    // XP2 declaration 0x21eaf30
    static GameCore::Definition::BehaviorTree * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21eafb0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21eafc0
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#include "CivTech/Libs/Database/include/Database_Interfaces.h"
#include "Civ6/Src/GameCore/Shared/Utilities.h"
inline void GameCore::Definition::BehaviorTree::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline int32 GameCore::Definition::BehaviorTree::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::BehaviorTree::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::BehaviorTree::GetCollectionIndex() const {
    return m_CollectionIndex;
}
inline uint32 GameCore::Definition::BehaviorTree::GetTreeNameHash() const {
    return m_TreeNameHash;
}

namespace GameCore::Definition {
inline void BehaviorTree::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
inline const char * BehaviorTree::GetTreeName() const {
    return m_TreeName.c_str();
}
}
namespace GameCore::Definition {
inline void BehaviorTree::SetTriggerCollection(TriggeredBehaviorTreeReferenceCollection && triggerCollection) {
    m_TriggerCollection = std::move(triggerCollection);
}
}

namespace Database { class IDatabaseConnection1; }

namespace GameCore::Definition {

// XP2 declaration 0x21eafd0
void ResolveReferences_BehaviorTreeTriggerCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::BehaviorTreeCollection & behaviorTree, const GameCore::Definition::TriggeredBehaviorTreeCollection & triggeredBehaviorTreeDefinitions);

} // namespace GameCore::Definition
