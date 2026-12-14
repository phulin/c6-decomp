#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class RandomAgendaForCivicAgendaTagCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<xp2::Type<"GameCore::Definition::RandomAgendaForCivicAgendaTagCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::AgendaTag>">> {
public:
    // XP2 declaration 0x229c210
    static const char * GetPropertySql();
    // XP2 declaration 0x229c2d0
    static void AssignProperty(GameCore::Definition::RandomAgendaForCivic * randomAgendaForCivic, GameCore::Definition::AgendaTagReferenceCollection && agendaTagCollection);
};

} // namespace xp2::GameCore::Definition
