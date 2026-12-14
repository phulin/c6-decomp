#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class AgendaRandomAgendaCollectionPropertyBuilder : public CollectionPropertyBuilder<AgendaRandomAgendaCollectionPropertyBuilder, RandomAgendaReferenceCollection> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::Agenda * agenda, GameCore::Definition::RandomAgendaReferenceCollection && randomAgendaCollection);
};

} // namespace GameCore::Definition
