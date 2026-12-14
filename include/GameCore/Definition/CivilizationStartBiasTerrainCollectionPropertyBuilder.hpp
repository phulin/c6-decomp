#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class CivilizationStartBiasTerrainCollectionPropertyBuilder : public CollectionPropertyBuilder<CivilizationStartBiasTerrainCollectionPropertyBuilder, StartBiasTerrainReferenceCollection> {
public:
    // XP2 declaration 0x228ac00
    static const char * GetPropertySql();
    // XP2 declaration 0x228ac90
    static void AssignProperty(GameCore::Definition::Civilization * civilization, GameCore::Definition::StartBiasTerrainReferenceCollection && startBiasTerrainCollection);
};

} // namespace GameCore::Definition
