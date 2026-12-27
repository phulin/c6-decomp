#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Agenda; }
namespace GameCore::Definition { class AgendaTag; }

#include "GameCore/Definition/AgendaReferenceCollection.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"
#include "GameCore/Definition/DefinitionReferenceCollection.hpp"

namespace GameCore::Definition {

class AgendaTagRandomAgendaCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::AgendaTagRandomAgendaCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Agenda> > {
public:
    // XP2 declaration 0x2282dd0
    static const char * GetPropertySql();
    // XP2 declaration 0x2282e10
    static void AssignProperty(GameCore::Definition::AgendaTag * agendaTag, GameCore::Definition::AgendaReferenceCollection && randomAgendaCollection);
};

} // namespace GameCore::Definition
