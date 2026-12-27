#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/Leader_XP2CollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Leader_XP2.hpp"
#include "au/GameCore/Definition/Leader_XP2CollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2201850
GameCore::Definition::Leader_XP2 * Leader_XP2CollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x223e0b0
    auto* row = new Leader_XP2();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetLeaderType(query->GetText(1));
    if (query->ColumnType(2) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetMinorCivBonusType(nullptr);
    } else {
        row->SetMinorCivBonusType(query->GetText(2));
    }
    row->SetIsOceanStart(query->GetBool(3));
    return row;
}





} // namespace GameCore::Definition
