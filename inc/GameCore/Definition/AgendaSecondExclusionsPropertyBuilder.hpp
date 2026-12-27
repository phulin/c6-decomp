#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Agenda; }

#include "GameCore/Definition/AgendaReferenceCollection.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"
#include "GameCore/Definition/DefinitionReferenceCollection.hpp"

namespace GameCore::Definition {

class AgendaSecondExclusionsPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::AgendaSecondExclusionsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Agenda> > {
public:
    // XP2 declaration 0x2282930
    static const char * GetPropertySql();
    // XP2 declaration 0x2282940
    static void AssignProperty(GameCore::Definition::Agenda * agenda, GameCore::Definition::AgendaReferenceCollection && secondExclusions);
};

} // namespace GameCore::Definition
