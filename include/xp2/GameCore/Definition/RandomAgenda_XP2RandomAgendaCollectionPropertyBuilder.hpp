#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class RandomAgenda_XP2RandomAgendaCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<xp2::Type<"GameCore::Definition::RandomAgenda_XP2RandomAgendaCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::RandomAgenda>">> {
public:
    // XP2 declaration 0x229c790
    static const char * GetPropertySql();
    // XP2 declaration 0x229c7a0
    static void AssignProperty(GameCore::Definition::RandomAgenda_XP2 * randomAgenda_XP2, GameCore::Definition::RandomAgendaReferenceCollection && randomAgendaCollection);
};

} // namespace xp2::GameCore::Definition
