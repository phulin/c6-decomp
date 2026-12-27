#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/GreatWork_ImprovementTypeCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/GreatWork_ImprovementType.hpp"
#include "au/GameCore/Definition/GreatWork_ImprovementTypeCollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21fde60
GameCore::Definition::GreatWork_ImprovementType * GreatWork_ImprovementTypeCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x22392d0
    auto* row = new GreatWork_ImprovementType();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetGreatWorkType(query->GetText(1));
    if (query->ColumnType(2) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetImprovementType(nullptr);
    } else {
        row->SetImprovementType(query->GetText(2));
    }
    if (query->ColumnType(3) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetResourceType(nullptr);
    } else {
        row->SetResourceType(query->GetText(3));
    }
    return row;
}





} // namespace GameCore::Definition
