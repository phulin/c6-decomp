#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NodeDefinition.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/NodeDefinition.cpp.h"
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
