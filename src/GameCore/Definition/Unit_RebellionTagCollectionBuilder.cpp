#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/Unit_RebellionTagCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Unit_RebellionTag.hpp"
#include "au/GameCore/Definition/Unit_RebellionTagCollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x221e610
GameCore::Definition::Unit_RebellionTag * Unit_RebellionTagCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2277290
    auto* row = new Unit_RebellionTag();
    row->SetDatabaseRowId(query->GetInt(0));
    if (query->ColumnType(1) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetForbiddenTag(nullptr);
    } else {
        row->SetForbiddenTag(query->GetText(1));
    }
    row->SetNumCreated(query->GetInt(2));
    row->SetRebellionLevel(query->GetInt(3));
    row->SetTag(query->GetText(4));
    return row;
}





} // namespace GameCore::Definition
