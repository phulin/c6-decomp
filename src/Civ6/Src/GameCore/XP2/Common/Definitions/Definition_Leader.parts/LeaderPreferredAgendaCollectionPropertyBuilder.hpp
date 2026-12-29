#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class AgendaPreferredLeader; }
namespace GameCore::Definition { class Leader; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

namespace GameCore::Definition {

class LeaderPreferredAgendaCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::LeaderPreferredAgendaCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::AgendaPreferredLeader> > {
public:
    // XP2 declaration 0x2299400
    static const char * GetPropertySql();
    // XP2 declaration 0x2299490
    static void AssignProperty(GameCore::Definition::Leader * leader, GameCore::Definition::AgendaPreferredLeaderReferenceCollection && preferredAgendaCollection);
};

} // namespace GameCore::Definition
