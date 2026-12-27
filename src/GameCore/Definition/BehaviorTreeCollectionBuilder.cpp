#include "String/BasicT.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Definition/BehaviorTreeCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/BehaviorTree.hpp"
#include "au/GameCore/Definition/BehaviorTreeCollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21eaf30
GameCore::Definition::BehaviorTree * BehaviorTreeCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2222d90
    auto* row = new BehaviorTree();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetTreeName(query->GetText(1));
    return row;
}





} // namespace GameCore::Definition
