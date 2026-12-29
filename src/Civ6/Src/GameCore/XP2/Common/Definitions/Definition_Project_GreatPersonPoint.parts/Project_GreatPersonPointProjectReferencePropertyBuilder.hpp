#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class Project; }
namespace GameCore::Definition { class Project_GreatPersonPoint; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

namespace GameCore::Definition {

class Project_GreatPersonPointProjectReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Project_GreatPersonPointProjectReferencePropertyBuilder> {
public:
    // XP2 declaration 0x229b930
    static const char * GetPropertySql();
    // XP2 declaration 0x229b940
    static void AssignProperty(GameCore::Definition::Project_GreatPersonPoint * project_GreatPersonPoint, const GameCore::Definition::Project * projectReference);
};

} // namespace GameCore::Definition
