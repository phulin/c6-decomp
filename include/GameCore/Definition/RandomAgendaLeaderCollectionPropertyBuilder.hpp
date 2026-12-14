#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class RandomAgendaLeaderCollectionPropertyBuilder : public CollectionPropertyBuilder<RandomAgendaLeaderCollectionPropertyBuilder, LeaderReferenceCollection> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::RandomAgenda * randomAgenda, GameCore::Definition::LeaderReferenceCollection && leaderCollection);
};

} // namespace GameCore::Definition
