#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
namespace GameCore::Definition {
inline const char * ImprovementCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Improvements";
}
}
namespace GameCore::Definition {
inline const char * ImprovementCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, AdjacentSeaResource, AdjacentToLand, AirSlots, Appeal, BarbarianCamp, Buildable, "
           "BuildInLine, BuildOnFrontier, CanBuildOutsideTerritory, Capturable, Coast, DefenseModifier, "
           "Description, DispersalGold, Domain, EnforceTerrain, Goody, GoodyNotify, GoodyRange, "
           "GrantFortification, Housing, Icon, ImprovementOnRemove, ImprovementType, MinimumAppeal, "
           "MovementChange, Name, NoAdjacentSpecialtyDistrict, OnePerCity, OnlyOpenBorders, PlunderAmount, "
           "PlunderType, PrereqCivic, PrereqTech, ReligiousUnitHealRate, Removable, RemoveOnEntry, "
           "RequiresAdjacentBonusOrLuxury, RequiresAdjacentLuxury, RequiresRiver, SameAdjacentValid, "
           "TilesPerGoody, TilesRequired, TraitType, ValidAdjacentTerrainAmount, WeaponSlots, Workable, "
           "YieldFromAppeal, YieldFromAppealPercent FROM Improvements ORDER BY rowid";
}
}
