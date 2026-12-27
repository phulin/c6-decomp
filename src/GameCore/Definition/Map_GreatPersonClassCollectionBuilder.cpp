#include "GameCore/Optional.inl"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Map_GreatPersonClassCollectionBuilder.hpp"
#include "GameCore/Definition/Map_GreatPersonClass.hpp"
#include "au/GameCore/Definition/Map_GreatPersonClassCollectionBuilder.cpp.h"

namespace GameCore::Definition {





// Linux XP2 RVA 0x2202460
Map_GreatPersonClass * Map_GreatPersonClassCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x223e990
    auto* row = new Map_GreatPersonClass();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetGreatPersonClassType(query->GetText(1));
    row->SetMapSizeType(query->GetText(2));
    if (query->ColumnType(3) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetMaxWorldInstances(nullptr);
    } else {
        row->SetMaxWorldInstances(query->GetInt(3));
    }
    return row;
}

} // namespace GameCore::Definition
