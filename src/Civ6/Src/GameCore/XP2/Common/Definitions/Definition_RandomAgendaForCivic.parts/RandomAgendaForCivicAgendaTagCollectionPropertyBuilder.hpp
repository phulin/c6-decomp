#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class AgendaTag; }
namespace GameCore::Definition { class RandomAgendaForCivic; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

namespace GameCore::Definition {

class RandomAgendaForCivicAgendaTagCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::RandomAgendaForCivicAgendaTagCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::AgendaTag> > {
public:
    // XP2 declaration 0x229c210
    static const char * GetPropertySql();
    // XP2 declaration 0x229c2d0
    static void AssignProperty(GameCore::Definition::RandomAgendaForCivic * randomAgendaForCivic, GameCore::Definition::AgendaTagReferenceCollection && agendaTagCollection);
};

} // namespace GameCore::Definition
