#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class Government; }
namespace GameCore::Definition { class Government_SlotCount; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

namespace GameCore::Definition {

class GovernmentGovernmentSlotsReferencePropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::GovernmentGovernmentSlotsReferencePropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Government_SlotCount> > {
public:
    // XP2 declaration 0x22949a0
    static const char * GetPropertySql();
    // XP2 declaration 0x2294a50
    static void AssignProperty(GameCore::Definition::Government * government, GameCore::Definition::Government_SlotCountReferenceCollection && governmentSlotsReference);
};

} // namespace GameCore::Definition
