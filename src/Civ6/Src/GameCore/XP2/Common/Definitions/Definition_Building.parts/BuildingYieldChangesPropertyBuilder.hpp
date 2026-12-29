#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class Building; }
namespace GameCore::Definition { class Building_YieldChange; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

namespace GameCore::Definition {

class BuildingYieldChangesPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::BuildingYieldChangesPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building_YieldChange> > {
public:
    // XP2 declaration 0x2286990
    static const char * GetPropertySql();
    // XP2 declaration 0x2286a20
    static void AssignProperty(GameCore::Definition::Building * building, GameCore::Definition::Building_YieldChangeReferenceCollection && yieldChanges);
};

} // namespace GameCore::Definition
