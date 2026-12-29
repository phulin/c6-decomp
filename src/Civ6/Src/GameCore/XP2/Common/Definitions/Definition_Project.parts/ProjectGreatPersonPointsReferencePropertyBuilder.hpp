#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class Project; }
namespace GameCore::Definition { class Project_GreatPersonPoint; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

namespace GameCore::Definition {

class ProjectGreatPersonPointsReferencePropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::ProjectGreatPersonPointsReferencePropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Project_GreatPersonPoint> > {
public:
    // XP2 declaration 0x229af80
    static const char * GetPropertySql();
    // XP2 declaration 0x229b010
    static void AssignProperty(GameCore::Definition::Project * project, GameCore::Definition::Project_GreatPersonPointReferenceCollection && greatPersonPointsReference);
};

} // namespace GameCore::Definition
