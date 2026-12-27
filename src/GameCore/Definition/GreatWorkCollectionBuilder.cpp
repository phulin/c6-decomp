#include "String/BasicT.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/GreatWorkCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/GreatWork.hpp"
#include "au/GameCore/Definition/GreatWorkCollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21fd6c0
GameCore::Definition::GreatWork * GreatWorkCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2238860
    auto* row = new GreatWork();
    row->SetDatabaseRowId(query->GetInt(0));
    if (query->ColumnType(1) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetAudio(nullptr);
    } else {
        row->SetAudio(query->GetText(1));
    }
    if (query->ColumnType(2) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetEraType(nullptr);
    } else {
        row->SetEraType(query->GetText(2));
    }
    if (query->ColumnType(3) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetGreatPersonIndividualType(nullptr);
    } else {
        row->SetGreatPersonIndividualType(query->GetText(3));
    }
    row->SetGreatWorkObjectType(query->GetText(4));
    row->SetGreatWorkType(query->GetText(5));
    if (query->ColumnType(6) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetImage(nullptr);
    } else {
        row->SetImage(query->GetText(6));
    }
    row->SetName(query->GetText(7));
    if (query->ColumnType(8) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetQuote(nullptr);
    } else {
        row->SetQuote(query->GetText(8));
    }
    row->SetTourism(query->GetInt(9));
    return row;
}





} // namespace GameCore::Definition
