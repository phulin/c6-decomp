#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class GreatPersonClass; }
namespace GameCore::Definition { class Project_GreatPersonPoint; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

namespace GameCore::Definition {

class Project_GreatPersonPointGreatPersonClassReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Project_GreatPersonPointGreatPersonClassReferencePropertyBuilder> {
public:
    // XP2 declaration 0x229b8e0
    static const char * GetPropertySql();
    // XP2 declaration 0x229b910
    static void AssignProperty(GameCore::Definition::Project_GreatPersonPoint * project_GreatPersonPoint, const GameCore::Definition::GreatPersonClass * greatPersonClassReference);
};

} // namespace GameCore::Definition
