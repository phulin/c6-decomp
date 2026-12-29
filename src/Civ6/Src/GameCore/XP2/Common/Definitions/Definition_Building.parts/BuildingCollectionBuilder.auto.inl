#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
namespace GameCore::Definition {
inline const char * BuildingCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Buildings";
}
}
namespace GameCore::Definition {
inline const char * BuildingCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, AdjacentCapital, AdjacentDistrict, AdjacentImprovement, AdjacentResource, "
           "AdjacentToMountain, AdvisorType, AllowsHolyCity, BuildingType, Capital, CitizenSlots, "
           "CityAdjacentTerrain, Coast, Cost, DefenseModifier, Description, EnabledByReligion, Entertainment, "
           "GovernmentTierRequirement, GrantFortification, Housing, InternalOnly, IsWonder, Maintenance, "
           "MaxPlayerInstances, MaxWorldInstances, MustBeAdjacentLand, MustBeLake, MustNotBeLake, MustPurchase, "
           "Name, ObsoleteEra, OuterDefenseHitPoints, OuterDefenseStrength, PrereqCivic, PrereqDistrict, "
           "PrereqTech, PurchaseYield, Quote, QuoteAudio, RegionalRange, RequiresAdjacentRiver, "
           "RequiresPlacement, RequiresReligion, RequiresRiver, TraitType, UnlocksGovernmentPolicy FROM "
           "Buildings ORDER BY rowid";
}
}
