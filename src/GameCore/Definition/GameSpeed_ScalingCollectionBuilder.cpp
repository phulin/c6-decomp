#include "GameCore/Definition/GameSpeed_ScalingCollectionBuilder.hpp"
#include "Database/interfaces.hpp"
#include "GameCore/Definition/game_speed_scaling.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f9ec0
GameSpeed_Scaling* GameSpeed_ScalingCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1* query) {
    auto row = std::make_unique<GameSpeed_Scaling>();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetDefaultCostMultiplier(query->GetInt(1));
    row->SetGameSpeedScalingType(query->GetText(2));
    row->SetGameSpeedType(query->GetText(3));
    row->SetScalingType(query->GetText(4));
    return row.release();
}

// Linux XP2 RVA 0x21f9fa0
const char* GameSpeed_ScalingCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from GameSpeed_Scalings";
}

// Linux XP2 RVA 0x21f9fb0
const char* GameSpeed_ScalingCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, DefaultCostMultiplier, GameSpeedScalingType, GameSpeedType, ScalingType FROM "
           "GameSpeed_Scalings ORDER BY rowid";
}

} // namespace GameCore::Definition
