#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class CivilizationStartBiasTerrainCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<xp2::Type<"GameCore::Definition::CivilizationStartBiasTerrainCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartBiasTerrain>">> {
public:
    // XP2 declaration 0x228ac00
    static const char * GetPropertySql();
    // XP2 declaration 0x228ac90
    static void AssignProperty(GameCore::Definition::Civilization * civilization, GameCore::Definition::StartBiasTerrainReferenceCollection && startBiasTerrainCollection);
};

} // namespace xp2::GameCore::Definition
