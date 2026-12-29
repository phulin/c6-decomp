#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class DiplomaticState; }
namespace GameCore::Definition { class DiplomaticStateTransition; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

namespace GameCore::Definition {

class DiplomaticStateTransitionsOutPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::DiplomaticStateTransitionsOutPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticStateTransition> > {
public:
    // XP2 declaration 0x228c590
    static const char * GetPropertySql();
    // XP2 declaration 0x228c620
    static void AssignProperty(GameCore::Definition::DiplomaticState * diplomaticState, GameCore::Definition::DiplomaticStateTransitionReferenceCollection && transitionsOut);
};

} // namespace GameCore::Definition
