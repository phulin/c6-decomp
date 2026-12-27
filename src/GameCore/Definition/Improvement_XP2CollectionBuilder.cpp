#include "GameCore/Definition/Improvement_XP2CollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Improvement_XP2.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "au/GameCore/Definition/Improvement_XP2CollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2200f40
GameCore::Definition::Improvement_XP2 * Improvement_XP2CollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x223d5a0
    auto* row = new Improvement_XP2();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetIsAllowImpassableMovement(query->GetBool(1));
    row->SetIsBuildOnAdjacentPlot(query->GetBool(2));
    row->SetIsDisasterResistant(query->GetBool(3));
    row->SetImprovementType(query->GetText(4));
    row->SetIsPreventsDrought(query->GetBool(5));
    return row;
}





} // namespace GameCore::Definition
