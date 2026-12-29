#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class Era; }
namespace GameCore::Definition { class StartingCivic; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

namespace GameCore::Definition {

class EraStartingCivicCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::EraStartingCivicCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingCivic> > {
public:
    // XP2 declaration 0x2291a20
    static const char * GetPropertySql();
    // XP2 declaration 0x2291a30
    static void AssignProperty(GameCore::Definition::Era * era, GameCore::Definition::StartingCivicReferenceCollection && startingCivicCollection);
};

} // namespace GameCore::Definition
