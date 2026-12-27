#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/DiplomaticVisibilitySource_XP1CollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/DiplomaticVisibilitySource_XP1.hpp"
#include "au/GameCore/Definition/DiplomaticVisibilitySource_XP1CollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f44c0
GameCore::Definition::DiplomaticVisibilitySource_XP1 * DiplomaticVisibilitySource_XP1CollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x222e000
    auto* row = new DiplomaticVisibilitySource_XP1();
    row->SetDatabaseRowId(query->GetInt(0));
    if (query->ColumnType(1) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetTradePostTrait(nullptr);
    } else {
        row->SetTradePostTrait(query->GetText(1));
    }
    row->SetVisibilitySourceType(query->GetText(2));
    return row;
}





} // namespace GameCore::Definition
