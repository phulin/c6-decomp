#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class NamedVolcanoVolcanoCivilizationsPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<xp2::Type<"GameCore::Definition::NamedVolcanoVolcanoCivilizationsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Civilization>">> {
public:
    // XP2 declaration 0x229a550
    static const char * GetPropertySql();
    // XP2 declaration 0x229a590
    static void AssignProperty(GameCore::Definition::NamedVolcano * namedVolcano, GameCore::Definition::CivilizationReferenceCollection && volcanoCivilizations);
};

} // namespace xp2::GameCore::Definition
