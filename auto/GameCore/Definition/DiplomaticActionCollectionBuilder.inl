#pragma once
#include "GameCore/Definition/DiplomaticActionCollectionBuilder.hpp"
namespace GameCore::Definition {
inline const char * DiplomaticActionCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from DiplomaticActions";
}
}
namespace GameCore::Definition {
inline const char * DiplomaticActionCollectionBuilder::GetBuilderSql() {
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
}
