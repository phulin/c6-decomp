#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class Government; }
namespace GameCore::Definition { class GovernmentTier; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

namespace GameCore::Definition {

class GovernmentTierGovernmentsOfTierPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::GovernmentTierGovernmentsOfTierPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Government> > {
public:
    // XP2 declaration 0x2294dd0
    static const char * GetPropertySql();
    // XP2 declaration 0x2294e00
    static void AssignProperty(GameCore::Definition::GovernmentTier * governmentTier, GameCore::Definition::GovernmentReferenceCollection && governmentsOfTier);
};

} // namespace GameCore::Definition
