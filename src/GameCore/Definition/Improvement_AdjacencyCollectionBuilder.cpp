#include "GameCore/Definition/Improvement_AdjacencyCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Improvement_Adjacency.hpp"
#include "au/GameCore/Definition/Improvement_AdjacencyCollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21ffca0
GameCore::Definition::Improvement_Adjacency * Improvement_AdjacencyCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x223b7b0
    auto* row = new Improvement_Adjacency();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetImprovementType(query->GetText(1));
    row->SetYieldChangeId(query->GetText(2));
    return row;
}





} // namespace GameCore::Definition
