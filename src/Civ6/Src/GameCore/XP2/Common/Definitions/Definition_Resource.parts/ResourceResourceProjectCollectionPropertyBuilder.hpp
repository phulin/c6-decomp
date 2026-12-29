#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class Project; }
namespace GameCore::Definition { class Resource; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

namespace GameCore::Definition {

class ResourceResourceProjectCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::ResourceResourceProjectCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Project> > {
public:
    // XP2 declaration 0x231fcb0
    static const char * GetPropertySql();
    // XP2 declaration 0x231fcc0
    static void AssignProperty(GameCore::Definition::Resource * resource, GameCore::Definition::ProjectReferenceCollection && resourceProjectCollection);
};

} // namespace GameCore::Definition
