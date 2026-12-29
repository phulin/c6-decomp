#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class Agenda; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

namespace GameCore::Definition {

class AgendaFirstExclusionsPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::AgendaFirstExclusionsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Agenda> > {
public:
    // XP2 declaration 0x2282270
    static const char * GetPropertySql();
    // XP2 declaration 0x22822d0
    static void AssignProperty(GameCore::Definition::Agenda * agenda, GameCore::Definition::AgendaReferenceCollection && firstExclusions);
};

} // namespace GameCore::Definition
