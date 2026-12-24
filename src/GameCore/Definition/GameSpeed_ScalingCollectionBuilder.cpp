#include "String/BasicT.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Definition/GameSpeed_ScalingCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/GameSpeed_Scaling.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f9ec0
GameCore::Definition::GameSpeed_Scaling * GameSpeed_ScalingCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2235450
    auto* row = new GameSpeed_Scaling();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetDefaultCostMultiplier(query->GetInt(1));
    row->SetGameSpeedScalingType(query->GetText(2));
    row->SetGameSpeedType(query->GetText(3));
    row->SetScalingType(query->GetText(4));
    return row;
}

// Linux XP2 RVA 0x21f9fa0
const char * GameSpeed_ScalingCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from GameSpeed_Scalings";
}

// Linux XP2 RVA 0x21f9fb0
const char * GameSpeed_ScalingCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, DefaultCostMultiplier, GameSpeedScalingType, GameSpeedType, ScalingType FROM "
           "GameSpeed_Scalings ORDER BY rowid";
}

} // namespace GameCore::Definition
