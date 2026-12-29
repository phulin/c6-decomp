#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class Era; }
namespace GameCore::Definition { class StartingBoostedCivic; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

namespace GameCore::Definition {

class EraStartingCivicBoostedCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::EraStartingCivicBoostedCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingBoostedCivic> > {
public:
    // XP2 declaration 0x22916a0
    static const char * GetPropertySql();
    // XP2 declaration 0x2291730
    static void AssignProperty(GameCore::Definition::Era * era, GameCore::Definition::StartingBoostedCivicReferenceCollection && startingCivicBoostedCollection);
};

} // namespace GameCore::Definition
