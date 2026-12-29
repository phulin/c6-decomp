#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class District; }
namespace GameCore::Definition { class Project; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

namespace GameCore::Definition {

class ProjectPrereqDistrictReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::ProjectPrereqDistrictReferencePropertyBuilder> {
public:
    // XP2 declaration 0x229b330
    static const char * GetPropertySql();
    // XP2 declaration 0x229b340
    static void AssignProperty(GameCore::Definition::Project * project, const GameCore::Definition::District * prereqDistrictReference);
};

} // namespace GameCore::Definition
