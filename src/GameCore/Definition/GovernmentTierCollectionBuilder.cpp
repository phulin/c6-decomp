#include "String/BasicT.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Definition/GovernmentTierCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/GovernmentTier.hpp"
#include "au/GameCore/Definition/GovernmentTierCollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21fb0b0
GameCore::Definition::GovernmentTier * GovernmentTierCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x22363d0
    auto* row = new GovernmentTier();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetSorting(query->GetInt(1));
    row->SetTierType(query->GetText(2));
    return row;
}





} // namespace GameCore::Definition
