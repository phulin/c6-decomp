#include "String/BasicT.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/TraitCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Trait.hpp"
#include "au/GameCore/Definition/TraitCollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x221a240
GameCore::Definition::Trait * TraitCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2272960
    auto* row = new Trait();
    row->SetDatabaseRowId(query->GetInt(0));
    if (query->ColumnType(1) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetDescription(nullptr);
    } else {
        row->SetDescription(query->GetText(1));
    }
    row->SetIsInternalOnly(query->GetBool(2));
    if (query->ColumnType(3) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetName(nullptr);
    } else {
        row->SetName(query->GetText(3));
    }
    row->SetTraitType(query->GetText(4));
    return row;
}





} // namespace GameCore::Definition
