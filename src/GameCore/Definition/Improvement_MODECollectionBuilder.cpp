#include "GameCore/Definition/Improvement_MODECollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Improvement_MODE.hpp"
#include "au/GameCore/Definition/Improvement_MODECollectionBuilder.cpp.h"

namespace GameCore::Definition {







} // namespace GameCore::Definition

namespace GameCore::Definition {

GameCore::Definition::Improvement_MODE * Improvement_MODECollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x223c050
    auto* row = new Improvement_MODE();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetIsCorporation(query->GetBool(1));
    row->SetImprovementType(query->GetText(2));
    row->SetIsIndustry(query->GetBool(3));
    return row;
}

} // namespace GameCore::Definition
