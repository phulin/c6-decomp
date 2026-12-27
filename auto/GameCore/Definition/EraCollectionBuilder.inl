#pragma once
#include "GameCore/Definition/EraCollectionBuilder.hpp"
namespace GameCore::Definition {
inline const char * EraCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Eras";
}
}
namespace GameCore::Definition {
inline const char * EraCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, ChronologyIndex, Description, EmbarkedUnitStrength, EraCivicBackgroundTexture, "
           "EraCivicBackgroundTextureOffsetX, EraTechBackgroundTexture, EraTechBackgroundTextureOffsetX, "
           "EraType, GreatPersonBaseCost, Name, TechTreeLayoutMethod, WarmongerLevelDescription, WarmongerPoints"
           " FROM Eras ORDER BY rowid";
}
}
