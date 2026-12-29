#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class Era; }
namespace GameCore::Definition { class StartingGovernment; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

namespace GameCore::Definition {

class EraStartingGovernmentCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::EraStartingGovernmentCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingGovernment> > {
public:
    // XP2 declaration 0x2291dd0
    static const char * GetPropertySql();
    // XP2 declaration 0x2291e60
    static void AssignProperty(GameCore::Definition::Era * era, GameCore::Definition::StartingGovernmentReferenceCollection && startingGovernmentCollection);
};

} // namespace GameCore::Definition
