#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Project; }
namespace GameCore::Definition { class Technology; }

#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class ProjectPrereqTechReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::ProjectPrereqTechReferencePropertyBuilder> {
public:
    // XP2 declaration 0x229b3c0
    static const char * GetPropertySql();
    // XP2 declaration 0x229b3d0
    static void AssignProperty(GameCore::Definition::Project * project, const GameCore::Definition::Technology * prereqTechReference);
};

} // namespace GameCore::Definition
