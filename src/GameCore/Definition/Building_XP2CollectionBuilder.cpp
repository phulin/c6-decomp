#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/Building_XP2CollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Building_XP2.hpp"
#include "au/GameCore/Definition/Building_XP2CollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21ee410
GameCore::Definition::Building_XP2 * Building_XP2CollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2227980
    auto* row = new Building_XP2();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetIsBlocksCoastalFlooding(query->GetBool(1));
    row->SetIsBridge(query->GetBool(2));
    row->SetBuildingType(query->GetText(3));
    row->SetIsCanalWonder(query->GetBool(4));
    row->SetCostMultiplierPerSeaLevel(query->GetInt(5));
    row->SetCostMultiplierPerTile(query->GetInt(6));
    row->SetEntertainmentBonusWithPower(query->GetInt(7));
    row->SetIsNuclearReactor(query->GetBool(8));
    row->SetIsPillage(query->GetBool(9));
    row->SetIsPreventsDrought(query->GetBool(10));
    row->SetIsPreventsFloods(query->GetBool(11));
    row->SetRequiredPower(query->GetInt(12));
    if (query->ColumnType(13) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetResourceTypeConvertedToPower(nullptr);
    } else {
        row->SetResourceTypeConvertedToPower(query->GetText(13));
    }
    return row;
}





} // namespace GameCore::Definition
