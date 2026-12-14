#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class NamedRiverRiverCivilizationsPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<xp2::Type<"GameCore::Definition::NamedRiverRiverCivilizationsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Civilization>">> {
public:
    // XP2 declaration 0x229a330
    static const char * GetPropertySql();
    // XP2 declaration 0x229a370
    static void AssignProperty(GameCore::Definition::NamedRiver * namedRiver, GameCore::Definition::CivilizationReferenceCollection && riverCivilizations);
};

} // namespace GameCore::Definition
