#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class LeaderPreferredAgendaCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<xp2::Type<"GameCore::Definition::LeaderPreferredAgendaCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::AgendaPreferredLeader>">> {
public:
    // XP2 declaration 0x2299400
    static const char * GetPropertySql();
    // XP2 declaration 0x2299490
    static void AssignProperty(GameCore::Definition::Leader * leader, GameCore::Definition::AgendaPreferredLeaderReferenceCollection && preferredAgendaCollection);
};

} // namespace GameCore::Definition
