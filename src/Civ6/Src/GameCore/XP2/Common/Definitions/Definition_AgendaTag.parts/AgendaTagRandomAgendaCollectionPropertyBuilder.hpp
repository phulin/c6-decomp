#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class Agenda; }
namespace GameCore::Definition { class AgendaTag; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

namespace GameCore::Definition {

class AgendaTagRandomAgendaCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::AgendaTagRandomAgendaCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Agenda> > {
public:
    // XP2 declaration 0x2282dd0
    static const char * GetPropertySql();
    // XP2 declaration 0x2282e10
    static void AssignProperty(GameCore::Definition::AgendaTag * agendaTag, GameCore::Definition::AgendaReferenceCollection && randomAgendaCollection);
};

} // namespace GameCore::Definition
