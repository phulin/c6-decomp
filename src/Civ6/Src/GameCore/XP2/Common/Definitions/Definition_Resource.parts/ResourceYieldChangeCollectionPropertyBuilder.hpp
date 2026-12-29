#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class Resource; }
namespace GameCore::Definition { class Resource_YieldChange; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

namespace GameCore::Definition {

class ResourceYieldChangeCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::ResourceYieldChangeCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Resource_YieldChange> > {
public:
    // XP2 declaration 0x23200f0
    static const char * GetPropertySql();
    // XP2 declaration 0x2320180
    static void AssignProperty(GameCore::Definition::Resource * resource, GameCore::Definition::Resource_YieldChangeReferenceCollection && yieldChangeCollection);
};

} // namespace GameCore::Definition
