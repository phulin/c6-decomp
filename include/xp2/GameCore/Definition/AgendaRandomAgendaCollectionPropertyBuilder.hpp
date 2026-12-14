#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class AgendaRandomAgendaCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<xp2::Type<"GameCore::Definition::AgendaRandomAgendaCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::RandomAgenda>">> {
public:
    // XP2 declaration 0x22825b0
    static const char * GetPropertySql();
    // XP2 declaration 0x2282640
    static void AssignProperty(GameCore::Definition::Agenda * agenda, GameCore::Definition::RandomAgendaReferenceCollection && randomAgendaCollection);
};

} // namespace xp2::GameCore::Definition
