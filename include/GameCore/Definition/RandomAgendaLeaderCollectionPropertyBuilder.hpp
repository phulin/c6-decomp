#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class RandomAgendaLeaderCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<xp2::Type<"GameCore::Definition::RandomAgendaLeaderCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Leader>">> {
public:
    // XP2 declaration 0x229bef0
    static const char * GetPropertySql();
    // XP2 declaration 0x229bf30
    static void AssignProperty(GameCore::Definition::RandomAgenda * randomAgenda, GameCore::Definition::LeaderReferenceCollection && leaderCollection);
};

} // namespace GameCore::Definition
