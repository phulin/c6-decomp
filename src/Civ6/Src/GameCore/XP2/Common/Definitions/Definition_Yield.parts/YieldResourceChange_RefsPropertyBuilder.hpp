#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class Resource_YieldChange; }
namespace GameCore::Definition { class Yield; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

namespace GameCore::Definition {

class YieldResourceChange_RefsPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::YieldResourceChange_RefsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Resource_YieldChange> > {
public:
    // XP2 declaration 0x2325870
    static const char * GetPropertySql();
    // XP2 declaration 0x2325880
    static void AssignProperty(GameCore::Definition::Yield * yield, GameCore::Definition::Resource_YieldChangeReferenceCollection && resourceChange_Refs);
};

} // namespace GameCore::Definition
