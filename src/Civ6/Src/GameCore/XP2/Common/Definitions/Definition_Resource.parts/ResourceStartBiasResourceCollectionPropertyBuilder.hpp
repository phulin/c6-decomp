#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class Resource; }
namespace GameCore::Definition { class StartBiasResource; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

namespace GameCore::Definition {

class ResourceStartBiasResourceCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::ResourceStartBiasResourceCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartBiasResource> > {
public:
    // XP2 declaration 0x231fce0
    static const char * GetPropertySql();
    // XP2 declaration 0x231fcf0
    static void AssignProperty(GameCore::Definition::Resource * resource, GameCore::Definition::StartBiasResourceReferenceCollection && startBiasResourceCollection);
};

} // namespace GameCore::Definition
