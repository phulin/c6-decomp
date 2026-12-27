#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Agenda; }

#include "GameCore/Definition/AgendaReferenceCollection.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"
#include "GameCore/Definition/DefinitionReferenceCollection.hpp"

namespace GameCore::Definition {

class AgendaFirstExclusionsPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::AgendaFirstExclusionsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Agenda> > {
public:
    // XP2 declaration 0x2282270
    static const char * GetPropertySql();
    // XP2 declaration 0x22822d0
    static void AssignProperty(GameCore::Definition::Agenda * agenda, GameCore::Definition::AgendaReferenceCollection && firstExclusions);
};

} // namespace GameCore::Definition
