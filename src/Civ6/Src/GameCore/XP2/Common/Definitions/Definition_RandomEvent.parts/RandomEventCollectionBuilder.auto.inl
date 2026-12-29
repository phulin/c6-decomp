#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent.h"
namespace GameCore::Definition {
inline const char * RandomEventCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from RandomEvents";
}
}
namespace GameCore::Definition {
inline const char * RandomEventCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, AvoidTerritory, ChanceIncreasePerDegree, ClimateChangePoints, Description, Duration, "
           "EffectOperatorType, EffectString, FertilityRemovalChance, Global, HaltsFloodFertility, "
           "HaltsStormFertility, Hexes, IceLoss, IconLarge, IconSmall, LongDescription, MinTurnAtRisk, "
           "MitigatedYieldReduction, Movement, Name, NaturalWonder, RandomEventType, Severity, Spacing, "
           "TargetCities, UnitTriggered FROM RandomEvents ORDER BY rowid";
}
}
