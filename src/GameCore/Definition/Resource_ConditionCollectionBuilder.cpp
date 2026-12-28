#include "GameCore/Definition/Resource_ConditionCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Resource_Condition.hpp"
#include "au/GameCore/Definition/Resource_ConditionCollectionBuilder.cpp.h"

namespace GameCore::Definition {







} // namespace GameCore::Definition

namespace GameCore::Definition {

GameCore::Definition::Resource_Condition * Resource_ConditionCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x226c4b0
    auto* row = new Resource_Condition();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetResourceType(query->GetText(1));
    row->SetIsUnlocksFromEffect(query->GetBool(2));
    return row;
}

} // namespace GameCore::Definition
