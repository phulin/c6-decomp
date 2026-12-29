#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ScoringLineItem.h"
namespace GameCore::Definition {
inline const char * ScoringLineItemCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from ScoringLineItems";
}
}
namespace GameCore::Definition {
inline const char * ScoringLineItemCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Buildings, Category, Cities, Civics, Converted, Districts, EraScore, GoldPerTurn, "
           "GreatPeople, LineItemType, Multiplier, Name, Pillage, Population, Religion, ScaleByCost, "
           "ScoringScenario1, ScoringScenario2, ScoringScenario3, Techs, TieBreakerPriority, Trade, Wonders FROM"
           " ScoringLineItems ORDER BY rowid";
}
}
