#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class Agenda; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

namespace GameCore::Definition {

class AgendaSecondExclusionsPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::AgendaSecondExclusionsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Agenda> > {
public:
    // XP2 declaration 0x2282930
    static const char * GetPropertySql();
    // XP2 declaration 0x2282940
    static void AssignProperty(GameCore::Definition::Agenda * agenda, GameCore::Definition::AgendaReferenceCollection && secondExclusions);
};

} // namespace GameCore::Definition
