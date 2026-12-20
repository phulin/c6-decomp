#include "GameCore/Definition/EmergencyRewardCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/EmergencyReward.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f6d20
GameCore::Definition::EmergencyReward * EmergencyRewardCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    auto row = std::make_unique<EmergencyReward>();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetIsBottomTier(query->GetBool(1));
    row->SetDescription(query->ColumnType(2) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(2));
    row->SetEmergencyType(query->GetText(3));
    row->SetIsFirstPlace(query->GetBool(4));
    row->SetModifierID(query->GetText(5));
    row->SetIsOnSuccess(query->GetBool(6));
    row->SetIsTopTier(query->GetBool(7));
    return row.release();
}

// Linux XP2 RVA 0x21f6e80
const char * EmergencyRewardCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from EmergencyRewards";
}

// Linux XP2 RVA 0x21f6e90
const char * EmergencyRewardCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, BottomTier, Description, EmergencyType, FirstPlace, ModifierID, OnSuccess, TopTier "
           "FROM EmergencyRewards ORDER BY rowid";
}

} // namespace GameCore::Definition
