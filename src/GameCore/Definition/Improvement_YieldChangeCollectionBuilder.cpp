#include "GameCore/Definition/Improvement_YieldChangeCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Improvement_YieldChange.hpp"
#include "au/GameCore/Definition/Improvement_YieldChangeCollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2201090
GameCore::Definition::Improvement_YieldChange * Improvement_YieldChangeCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x223d630
    auto* row = new Improvement_YieldChange();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetImprovementType(query->GetText(1));
    row->SetYieldChange(query->GetInt(2));
    row->SetYieldType(query->GetText(3));
    return row;
}





} // namespace GameCore::Definition
