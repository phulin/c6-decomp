#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class Alliance; }
namespace GameCore::Definition { class DiplomaticAction; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

namespace GameCore::Definition {

class AllianceActionCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::AllianceActionCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticAction> > {
public:
    // XP2 declaration 0x2282fa0
    static const char * GetPropertySql();
    // XP2 declaration 0x2283000
    static void AssignProperty(GameCore::Definition::Alliance * alliance, GameCore::Definition::DiplomaticActionReferenceCollection && actionCollection);
};

} // namespace GameCore::Definition
