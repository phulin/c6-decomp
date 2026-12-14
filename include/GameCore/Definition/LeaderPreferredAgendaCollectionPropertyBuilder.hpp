#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class LeaderPreferredAgendaCollectionPropertyBuilder : public CollectionPropertyBuilder<LeaderPreferredAgendaCollectionPropertyBuilder, AgendaPreferredLeaderReferenceCollection> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::Leader * leader, GameCore::Definition::AgendaPreferredLeaderReferenceCollection && preferredAgendaCollection);
};

} // namespace GameCore::Definition
