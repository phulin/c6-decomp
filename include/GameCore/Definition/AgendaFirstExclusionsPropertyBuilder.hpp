#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class AgendaFirstExclusionsPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<xp2::Type<"GameCore::Definition::AgendaFirstExclusionsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Agenda>">> {
public:
    // XP2 declaration 0x2282270
    static const char * GetPropertySql();
    // XP2 declaration 0x22822d0
    static void AssignProperty(GameCore::Definition::Agenda * agenda, GameCore::Definition::AgendaReferenceCollection && firstExclusions);
};

} // namespace GameCore::Definition
