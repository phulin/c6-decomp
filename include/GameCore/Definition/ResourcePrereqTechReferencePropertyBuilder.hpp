#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class ResourcePrereqTechReferencePropertyBuilder : public ScalerPropertyBuilder<ResourcePrereqTechReferencePropertyBuilder> {
public:
    // XP2 declaration 0x231fc80
    static const char * GetPropertySql();
    // XP2 declaration 0x231fc90
    static void AssignProperty(GameCore::Definition::Resource * resource, const GameCore::Definition::Technology * prereqTechReference);
};

} // namespace GameCore::Definition
