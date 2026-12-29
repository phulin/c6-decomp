#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class Building; }
namespace GameCore::Definition { class BuildingReplace; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

namespace GameCore::Definition {

class BuildingReplacesCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::BuildingReplacesCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::BuildingReplace> > {
public:
    // XP2 declaration 0x2285c20
    static const char * GetPropertySql();
    // XP2 declaration 0x2285c30
    static void AssignProperty(GameCore::Definition::Building * building, GameCore::Definition::BuildingReplaceReferenceCollection && replacesCollection);
};

} // namespace GameCore::Definition
