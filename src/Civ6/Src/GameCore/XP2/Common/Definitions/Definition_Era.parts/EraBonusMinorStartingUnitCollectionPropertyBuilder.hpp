#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class BonusMinorStartingUnit; }
namespace GameCore::Definition { class Era; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

namespace GameCore::Definition {

class EraBonusMinorStartingUnitCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::EraBonusMinorStartingUnitCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::BonusMinorStartingUnit> > {
public:
    // XP2 declaration 0x2290c40
    static const char * GetPropertySql();
    // XP2 declaration 0x2290cf0
    static void AssignProperty(GameCore::Definition::Era * era, GameCore::Definition::BonusMinorStartingUnitReferenceCollection && bonusMinorStartingUnitCollection);
};

} // namespace GameCore::Definition
