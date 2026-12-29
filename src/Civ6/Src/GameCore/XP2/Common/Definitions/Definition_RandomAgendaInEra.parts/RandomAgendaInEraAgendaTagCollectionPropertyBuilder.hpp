#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class AgendaTag; }
namespace GameCore::Definition { class RandomAgendaInEra; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

namespace GameCore::Definition {

class RandomAgendaInEraAgendaTagCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::RandomAgendaInEraAgendaTagCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::AgendaTag> > {
public:
    // XP2 declaration 0x229c670
    static const char * GetPropertySql();
    // XP2 declaration 0x229c6b0
    static void AssignProperty(GameCore::Definition::RandomAgendaInEra * randomAgendaInEra, GameCore::Definition::AgendaTagReferenceCollection && agendaTagCollection);
};

} // namespace GameCore::Definition
