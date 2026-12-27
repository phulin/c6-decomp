#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/StartEra_XP2CollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/StartEra_XP2.hpp"
#include "au/GameCore/Definition/StartEra_XP2CollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2218460
GameCore::Definition::StartEra_XP2 * StartEra_XP2CollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x226f080
    auto* row = new StartEra_XP2();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetDiploVP(query->GetInt(1));
    if (query->ColumnType(2) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetEraType(nullptr);
    } else {
        row->SetEraType(query->GetText(2));
    }
    return row;
}





} // namespace GameCore::Definition
