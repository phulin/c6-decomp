#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era_XP1.h"
#include "au/GameCore/Definition/Era_XP1CollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f7f80
Era_XP1 * Era_XP1CollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2232e80
    auto* row = new Era_XP1();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetEraType(query->GetText(1));
    if (query->ColumnType(2) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetGameEraMaximumTurns(nullptr);
    } else {
        row->SetGameEraMaximumTurns(query->GetInt(2));
    }
    if (query->ColumnType(3) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetGameEraMinimumTurns(nullptr);
    } else {
        row->SetGameEraMinimumTurns(query->GetInt(3));
    }
    row->SetLiberatedEnvoys(query->GetInt(4));
    return row;
}

} // namespace GameCore::Definition
