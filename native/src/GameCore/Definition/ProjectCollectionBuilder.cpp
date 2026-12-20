#include "GameCore/Definition/ProjectCollectionBuilder.hpp"
#include "GameCore/Definition/Project.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2206640
const char * ProjectCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Projects";
}

// Linux XP2 RVA 0x2206650
const char * ProjectCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, AdvisorType, AmenitiesWhileActive, Cost, CostProgressionModel, CostProgressionParam1, "
           "Description, MaxPlayerInstances, Name, OuterDefenseRepair, PopupText, PrereqCivic, PrereqDistrict, "
           "PrereqResource, PrereqTech, ProjectType, RequiredBuilding, ShortName, SpaceRace, UnlocksFromEffect, "
           "VisualBuildingType, WMD FROM Projects ORDER BY rowid";
}

} // namespace GameCore::Definition
