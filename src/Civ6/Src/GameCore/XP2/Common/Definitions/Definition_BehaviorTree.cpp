#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include <utility>
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BehaviorTree.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BehaviorTree.parts/BehaviorTree.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TriggeredBehaviorTree.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TriggeredBehaviorTree.parts/TriggeredBehaviorTree.auto.inl"
#include "Reconstruction/inc/Libraries.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Reconstruction/inc/GameCore/Definition/Functions.hpp"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"

namespace GameCore::Definition {

class BehaviorTreeTriggerCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::BehaviorTreeTriggerCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::TriggeredBehaviorTree> > {
public:
    // XP2 declaration 0x2283d00
    static const char * GetPropertySql();
    // XP2 declaration 0x2283d70
    static void AssignProperty(GameCore::Definition::BehaviorTree * behaviorTree, GameCore::Definition::TriggeredBehaviorTreeReferenceCollection && triggerCollection);
};

inline const char * BehaviorTreeTriggerCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from TriggeredBehaviorTrees as T1 "
           "inner join BehaviorTrees as T2 on T2.TreeName = T1.TreeName "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

inline void BehaviorTreeTriggerCollectionPropertyBuilder::AssignProperty(BehaviorTree * behaviorTree, TriggeredBehaviorTreeReferenceCollection && triggerCollection) {
    behaviorTree->SetTriggerCollection(std::move(triggerCollection));
}

// Linux XP2 RVA 0x21eaf30
GameCore::Definition::BehaviorTree * BehaviorTreeCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2222d90
    auto* row = new BehaviorTree();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetTreeName(query->GetText(1));
    return row;
}

// Linux XP2 RVA 0x21eafd0
void ResolveReferences_BehaviorTreeTriggerCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::BehaviorTreeCollection & rows, const GameCore::Definition::TriggeredBehaviorTreeCollection & targets) {
    BehaviorTreeTriggerCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21eaef0
void BehaviorTree::SetTreeName(const char * treeName) {
    if (treeName) {
        m_TreeName = treeName;
        m_TreeNameHash = GameCore::Utilities::MakeHash(treeName);
    } else {
        m_TreeName.Empty();
        m_TreeNameHash = 0;
    }
}

// Linux XP2 RVA 0x21eafb0
const char * BehaviorTreeCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from BehaviorTrees";
}

// Linux XP2 RVA 0x21eafc0
const char * BehaviorTreeCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, TreeName FROM BehaviorTrees ORDER BY rowid";
}

} // namespace GameCore::Definition
