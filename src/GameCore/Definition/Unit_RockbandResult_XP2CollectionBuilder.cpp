#include "GameCore/Definition/Unit_RockbandResult_XP2CollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Unit_RockbandResult_XP2.hpp"
#include "au/GameCore/Definition/Unit_RockbandResult_XP2CollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x221e7b0
GameCore::Definition::Unit_RockbandResult_XP2 * Unit_RockbandResult_XP2CollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2277320
    auto* row = new Unit_RockbandResult_XP2();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetAlbumSales(query->GetInt(1));
    row->SetBaseProbability(query->GetInt(2));
    row->SetDescription(query->GetText(3));
    row->SetIsDies(query->GetBool(4));
    row->SetIsExtraPromotion(query->GetBool(5));
    row->SetIsGainsLevel(query->GetBool(6));
    row->SetName(query->GetText(7));
    row->SetPerformanceStars(query->GetInt(8));
    row->SetResultType(query->GetText(9));
    row->SetTourismBomb(query->GetInt(10));
    return row;
}





} // namespace GameCore::Definition
