#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class AgendaSecondExclusionsPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<xp2::Type<"GameCore::Definition::AgendaSecondExclusionsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Agenda>">> {
public:
    // XP2 declaration 0x2282930
    static const char * GetPropertySql();
    // XP2 declaration 0x2282940
    static void AssignProperty(GameCore::Definition::Agenda * agenda, GameCore::Definition::AgendaReferenceCollection && secondExclusions);
};

} // namespace xp2::GameCore::Definition
