#include "GameCore/Definition/EraCollectionBuilder.hpp"
#include "GameCore/Definition/Era.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f7e80
const char * EraCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Eras";
}

// Linux XP2 RVA 0x21f7e90
const char * EraCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, ChronologyIndex, Description, EmbarkedUnitStrength, EraCivicBackgroundTexture, "
           "EraCivicBackgroundTextureOffsetX, EraTechBackgroundTexture, EraTechBackgroundTextureOffsetX, "
           "EraType, GreatPersonBaseCost, Name, TechTreeLayoutMethod, WarmongerLevelDescription, WarmongerPoints"
           " FROM Eras ORDER BY rowid";
}

} // namespace GameCore::Definition
