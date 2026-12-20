#include "GameCore/Definition/DiplomaticActionCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/DiplomaticAction.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f2780
GameCore::Definition::DiplomaticAction * DiplomaticActionCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    auto row = std::make_unique<DiplomaticAction>();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetIsAgreement(query->GetBool(1));
    row->SetCaptureWarmongerPercent(query->GetInt(2));
    row->SetCivilopediaKey(query->ColumnType(3) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(3));
    row->SetCost(query->GetInt(4));
    row->SetDenouncementTurnsRequired(query->GetInt(5));
    row->SetDescription(query->ColumnType(6) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(6));
    row->SetDiplomaticActionType(query->GetText(7));
    row->SetDuration(query->GetInt(8));
    row->SetInitiatorObsoleteCivic(query->ColumnType(9) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(9));
    row->SetInitiatorPrereqCivic(query->ColumnType(10) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(10));
    row->SetInitiatorPrereqTech(query->ColumnType(11) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(11));
    row->SetName(query->ColumnType(12) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(12));
    row->SetIsNoCurrentDefensivePact(query->GetBool(13));
    row->SetIsNoCurrentDelegation(query->GetBool(14));
    row->SetIsNoCurrentDenunciation(query->GetBool(15));
    row->SetIsNoCurrentDOF(query->GetBool(16));
    row->SetIsNoCurrentEmbassy(query->GetBool(17));
    row->SetIsNoCurrentOpenBorders(query->GetBool(18));
    row->SetIsNoCurrentResearchAgreement(query->GetBool(19));
    row->SetRazeWarmongerPercent(query->GetInt(20));
    row->SetIsRequiresAdjacentEmpires(query->GetBool(21));
    row->SetIsRequiresAlliance(query->GetBool(22));
    row->SetIsRequiresArchaeologyIntrusion(query->GetBool(23));
    row->SetIsRequiresCapitalPath(query->GetBool(24));
    row->SetIsRequiresConvertedCity(query->GetBool(25));
    row->SetIsRequiresEspionageIntrusion(query->GetBool(26));
    row->SetRequiresLeadXEras(query->GetInt(27));
    row->SetIsRequiresOccupiedCity(query->GetBool(28));
    row->SetIsRequiresOccupiedFriendlyCity(query->GetBool(29));
    row->SetIsRequiresTeamMembership(query->GetBool(30));
    row->SetIsRequiresWarOnAlliedCityState(query->GetBool(31));
    row->SetTargetPrereqCivic(query->ColumnType(32) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(32));
    row->SetTargetPrereqTech(query->ColumnType(33) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(33));
    row->SetUIGroup(query->ColumnType(34) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(34));
    row->SetWarmongerPercent(query->GetInt(35));
    return row.release();
}

// Linux XP2 RVA 0x21f2cc0
const char * DiplomaticActionCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from DiplomaticActions";
}

// Linux XP2 RVA 0x21f2cd0
const char * DiplomaticActionCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Agreement, CaptureWarmongerPercent, CivilopediaKey, Cost, DenouncementTurnsRequired, "
           "Description, DiplomaticActionType, Duration, InitiatorObsoleteCivic, InitiatorPrereqCivic, "
           "InitiatorPrereqTech, Name, NoCurrentDefensivePact, NoCurrentDelegation, NoCurrentDenunciation, "
           "NoCurrentDOF, NoCurrentEmbassy, NoCurrentOpenBorders, NoCurrentResearchAgreement, "
           "RazeWarmongerPercent, RequiresAdjacentEmpires, RequiresAlliance, RequiresArchaeologyIntrusion, "
           "RequiresCapitalPath, RequiresConvertedCity, RequiresEspionageIntrusion, RequiresLeadXEras, "
           "RequiresOccupiedCity, RequiresOccupiedFriendlyCity, RequiresTeamMembership, "
           "RequiresWarOnAlliedCityState, TargetPrereqCivic, TargetPrereqTech, UIGroup, WarmongerPercent FROM "
           "DiplomaticActions ORDER BY rowid";
}

} // namespace GameCore::Definition
