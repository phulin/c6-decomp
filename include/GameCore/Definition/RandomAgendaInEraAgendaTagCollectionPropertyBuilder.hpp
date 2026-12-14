#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class RandomAgendaInEraAgendaTagCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<xp2::Type<"GameCore::Definition::RandomAgendaInEraAgendaTagCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::AgendaTag>">> {
public:
    // XP2 declaration 0x229c670
    static const char * GetPropertySql();
    // XP2 declaration 0x229c6b0
    static void AssignProperty(GameCore::Definition::RandomAgendaInEra * randomAgendaInEra, GameCore::Definition::AgendaTagReferenceCollection && agendaTagCollection);
};

} // namespace GameCore::Definition
