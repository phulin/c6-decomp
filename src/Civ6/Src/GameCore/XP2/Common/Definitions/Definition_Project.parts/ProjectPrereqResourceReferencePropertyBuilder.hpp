#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class Project; }
namespace GameCore::Definition { class Resource; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

namespace GameCore::Definition {

class ProjectPrereqResourceReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::ProjectPrereqResourceReferencePropertyBuilder> {
public:
    // XP2 declaration 0x229b390
    static const char * GetPropertySql();
    // XP2 declaration 0x229b3a0
    static void AssignProperty(GameCore::Definition::Project * project, const GameCore::Definition::Resource * prereqResourceReference);
};

} // namespace GameCore::Definition
