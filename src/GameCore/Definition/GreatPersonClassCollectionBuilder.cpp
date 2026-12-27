#include "String/BasicT.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Optional.inl"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/GreatPersonClassCollectionBuilder.hpp"
#include "GameCore/Definition/GreatPersonClass.hpp"
#include "au/GameCore/Definition/GreatPersonClassCollectionBuilder.cpp.h"

namespace GameCore::Definition {





// Linux XP2 RVA 0x21fc360
GreatPersonClass * GreatPersonClassCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x22376a0
    auto* row = new GreatPersonClass();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetActionIcon(query->GetText(1));
    row->SetIsAvailableInTimeline(query->GetBool(2));
    row->SetDistrictType(query->GetText(3));
    row->SetIsGenerateDuplicateIndividuals(query->GetBool(4));
    row->SetGreatPersonClassType(query->GetText(5));
    row->SetIconString(query->GetText(6));
    if (query->ColumnType(7) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetMaxPlayerInstances(Optional<int>(nullptr));
    } else {
        row->SetMaxPlayerInstances(Optional<int>(query->GetInt(7)));
    }
    row->SetName(query->GetText(8));
    if (query->ColumnType(9) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetPseudoYieldType(nullptr);
    } else {
        row->SetPseudoYieldType(query->GetText(9));
    }
    row->SetUnitType(query->GetText(10));
    return row;
}

} // namespace GameCore::Definition
