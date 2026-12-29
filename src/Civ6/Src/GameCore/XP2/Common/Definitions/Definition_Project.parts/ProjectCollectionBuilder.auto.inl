#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.h"
namespace GameCore::Definition {
inline const char * ProjectCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Projects";
}
}
namespace GameCore::Definition {
inline const char * ProjectCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, AdvisorType, AmenitiesWhileActive, Cost, CostProgressionModel, CostProgressionParam1, "
           "Description, MaxPlayerInstances, Name, OuterDefenseRepair, PopupText, PrereqCivic, PrereqDistrict, "
           "PrereqResource, PrereqTech, ProjectType, RequiredBuilding, ShortName, SpaceRace, UnlocksFromEffect, "
           "VisualBuildingType, WMD FROM Projects ORDER BY rowid";
}
}
