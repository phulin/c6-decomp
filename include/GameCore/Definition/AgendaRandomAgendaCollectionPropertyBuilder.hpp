#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class AgendaRandomAgendaCollectionPropertyBuilder : public CollectionPropertyBuilder<AgendaRandomAgendaCollectionPropertyBuilder, RandomAgendaReferenceCollection> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::Agenda * agenda, GameCore::Definition::RandomAgendaReferenceCollection && randomAgendaCollection);
};

} // namespace GameCore::Definition
