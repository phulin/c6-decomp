#include "GameCore/Definition/NodeDefinitionCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/NodeDefinition.hpp"
#include "au/GameCore/Definition/NodeDefinitionCollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x22047d0
GameCore::Definition::NodeDefinition * NodeDefinitionCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2240fb0
    auto* row = new NodeDefinition();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetDescription(query->GetText(1));
    row->SetNodeId(query->GetInt(2));
    row->SetNodeType(query->GetText(3));
    row->SetShapeId(query->GetInt(4));
    return row;
}





} // namespace GameCore::Definition
