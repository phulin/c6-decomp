#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class Civic; }
namespace GameCore::Definition { class Project; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

namespace GameCore::Definition {

class ProjectPrereqCivicReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::ProjectPrereqCivicReferencePropertyBuilder> {
public:
    // XP2 declaration 0x229b300
    static const char * GetPropertySql();
    // XP2 declaration 0x229b310
    static void AssignProperty(GameCore::Definition::Project * project, const GameCore::Definition::Civic * prereqCivicReference);
};

} // namespace GameCore::Definition
