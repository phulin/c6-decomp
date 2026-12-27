#include "String/BasicT.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Definition/NamedLakeCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/NamedLake.hpp"
#include "au/GameCore/Definition/NamedLakeCollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x22039f0
GameCore::Definition::NamedLake * NamedLakeCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x223fcf0
    auto* row = new NamedLake();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetName(query->GetText(1));
    row->SetNamedLakeType(query->GetText(2));
    return row;
}





} // namespace GameCore::Definition
