#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/Project_MODECollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Project_MODE.hpp"
#include "au/GameCore/Definition/Project_MODECollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2206ca0
GameCore::Definition::Project_MODE * Project_MODECollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2243500
    auto* row = new Project_MODE();
    row->SetDatabaseRowId(query->GetInt(0));
    if (query->ColumnType(1) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetPrereqImprovement(nullptr);
    } else {
        row->SetPrereqImprovement(query->GetText(1));
    }
    row->SetProjectType(query->GetText(2));
    if (query->ColumnType(3) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetResourceType(nullptr);
    } else {
        row->SetResourceType(query->GetText(3));
    }
    return row;
}





} // namespace GameCore::Definition
