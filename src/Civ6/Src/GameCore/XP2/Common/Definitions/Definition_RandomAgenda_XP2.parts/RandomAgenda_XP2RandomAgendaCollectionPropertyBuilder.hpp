#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class RandomAgenda; }
namespace GameCore::Definition { class RandomAgenda_XP2; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

namespace GameCore::Definition {

class RandomAgenda_XP2RandomAgendaCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::RandomAgenda_XP2RandomAgendaCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::RandomAgenda> > {
public:
    // XP2 declaration 0x229c790
    static const char * GetPropertySql();
    // XP2 declaration 0x229c7a0
    static void AssignProperty(GameCore::Definition::RandomAgenda_XP2 * randomAgenda_XP2, GameCore::Definition::RandomAgendaReferenceCollection && randomAgendaCollection);
};

} // namespace GameCore::Definition
