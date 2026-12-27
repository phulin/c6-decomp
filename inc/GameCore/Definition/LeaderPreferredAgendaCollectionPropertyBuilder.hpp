#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class AgendaPreferredLeader; }
namespace GameCore::Definition { class Leader; }

#include "GameCore/Definition/AgendaPreferredLeaderReferenceCollection.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"
#include "GameCore/Definition/DefinitionReferenceCollection.hpp"

namespace GameCore::Definition {

class LeaderPreferredAgendaCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::LeaderPreferredAgendaCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::AgendaPreferredLeader> > {
public:
    // XP2 declaration 0x2299400
    static const char * GetPropertySql();
    // XP2 declaration 0x2299490
    static void AssignProperty(GameCore::Definition::Leader * leader, GameCore::Definition::AgendaPreferredLeaderReferenceCollection && preferredAgendaCollection);
};

} // namespace GameCore::Definition
