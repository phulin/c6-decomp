#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class Resource; }
namespace GameCore::Definition { class Technology; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

namespace GameCore::Definition {

class ResourcePrereqTechReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::ResourcePrereqTechReferencePropertyBuilder> {
public:
    // XP2 declaration 0x231fc80
    static const char * GetPropertySql();
    // XP2 declaration 0x231fc90
    static void AssignProperty(GameCore::Definition::Resource * resource, const GameCore::Definition::Technology * prereqTechReference);
};

} // namespace GameCore::Definition
