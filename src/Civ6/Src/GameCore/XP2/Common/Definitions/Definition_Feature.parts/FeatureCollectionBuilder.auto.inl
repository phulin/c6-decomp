#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.h"
namespace GameCore::Definition {
inline const char * FeatureCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Features";
}
}
namespace GameCore::Definition {
inline const char * FeatureCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, AddCivic, AddsFreshWater, Adjacent, AntiquityPriority, Appeal, Coast, CustomPlacement,"
           " DangerValue, DefenseModifier, Description, DoubleAdjacentTerrainYield, FeatureType, "
           "FollowRulesInWB, Forest, Impassable, Lake, MaxDistanceLand, MinDistanceLand, MinDistanceNW, "
           "MovementChange, Name, NaturalWonder, NoAdjacentFeatures, NoCoast, NoResource, NoRiver, NotCliff, "
           "NotNearFeature, Quote, QuoteAudio, Removable, RemoveTech, RequiresRiver, Settlement, "
           "SightThroughModifier, Tiles FROM Features ORDER BY rowid";
}
}
