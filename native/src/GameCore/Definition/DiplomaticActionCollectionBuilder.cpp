#include "String/BasicT.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/DiplomaticActionCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/DiplomaticAction.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f2780
GameCore::Definition::DiplomaticAction * DiplomaticActionCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x222b850
    auto* row = new DiplomaticAction();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetIsAgreement(query->GetBool(1));
    row->SetCaptureWarmongerPercent(query->GetInt(2));
    if (query->ColumnType(3) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetCivilopediaKey(nullptr);
    } else {
        row->SetCivilopediaKey(query->GetText(3));
    }
    row->SetCost(query->GetInt(4));
    row->SetDenouncementTurnsRequired(query->GetInt(5));
    if (query->ColumnType(6) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetDescription(nullptr);
    } else {
        row->SetDescription(query->GetText(6));
    }
    row->SetDiplomaticActionType(query->GetText(7));
    row->SetDuration(query->GetInt(8));
    if (query->ColumnType(9) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetInitiatorObsoleteCivic(nullptr);
    } else {
        row->SetInitiatorObsoleteCivic(query->GetText(9));
    }
    if (query->ColumnType(10) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetInitiatorPrereqCivic(nullptr);
    } else {
        row->SetInitiatorPrereqCivic(query->GetText(10));
    }
    if (query->ColumnType(11) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetInitiatorPrereqTech(nullptr);
    } else {
        row->SetInitiatorPrereqTech(query->GetText(11));
    }
    if (query->ColumnType(12) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetName(nullptr);
    } else {
        row->SetName(query->GetText(12));
    }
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
    if (query->ColumnType(32) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetTargetPrereqCivic(nullptr);
    } else {
        row->SetTargetPrereqCivic(query->GetText(32));
    }
    if (query->ColumnType(33) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetTargetPrereqTech(nullptr);
    } else {
        row->SetTargetPrereqTech(query->GetText(33));
    }
    if (query->ColumnType(34) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetUIGroup(nullptr);
    } else {
        row->SetUIGroup(query->GetText(34));
    }
    row->SetWarmongerPercent(query->GetInt(35));
    return row;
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
