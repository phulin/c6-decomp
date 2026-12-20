#include "GameCore/Definition/EmergencyAllianceCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/EmergencyAlliance.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f5f70
GameCore::Definition::EmergencyAlliance * EmergencyAllianceCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    auto row = std::make_unique<EmergencyAlliance>();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetDuration(query->GetInt(1));
    row->SetEmergencyText(query->GetText(2));
    row->SetEmergencyType(query->GetText(3));
    row->SetGoalText(query->GetText(4));
    row->SetGoalTrigger(query->GetText(5));
    row->SetIsInformTarget(query->GetBool(6));
    row->SetIsKillFriendship(query->GetBool(7));
    row->SetLockoutTime(query->GetInt(8));
    row->SetMemberRequirementSet(query->ColumnType(9) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(9));
    row->SetName(query->GetText(10));
    row->SetIsOpenBorders(query->GetBool(11));
    row->SetIsRemovesWarState(query->GetBool(12));
    row->SetIsShareVis(query->GetBool(13));
    row->SetTargetRequirementSet(query->ColumnType(14) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(14));
    row->SetTrigger(query->GetText(15));
    row->SetIsWarOnTarget(query->GetBool(16));
    return row.release();
}

// Linux XP2 RVA 0x21f6210
const char * EmergencyAllianceCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from EmergencyAlliances";
}

// Linux XP2 RVA 0x21f6220
const char * EmergencyAllianceCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Duration, EmergencyText, EmergencyType, GoalText, GoalTrigger, InformTarget, "
           "KillFriendship, LockoutTime, MemberRequirementSet, Name, OpenBorders, RemovesWarState, ShareVis, "
           "TargetRequirementSet, Trigger, WarOnTarget FROM EmergencyAlliances ORDER BY rowid";
}

} // namespace GameCore::Definition
