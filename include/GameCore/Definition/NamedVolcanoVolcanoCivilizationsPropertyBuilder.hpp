#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class NamedVolcanoVolcanoCivilizationsPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<xp2::Type<"GameCore::Definition::NamedVolcanoVolcanoCivilizationsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Civilization>">> {
public:
    // XP2 declaration 0x229a550
    static const char * GetPropertySql();
    // XP2 declaration 0x229a590
    static void AssignProperty(GameCore::Definition::NamedVolcano * namedVolcano, GameCore::Definition::CivilizationReferenceCollection && volcanoCivilizations);
};

} // namespace GameCore::Definition
