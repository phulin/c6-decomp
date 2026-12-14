#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class ResourcePrereqTechReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::ResourcePrereqTechReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x231fc80
    static const char * GetPropertySql();
    // XP2 declaration 0x231fc90
    static void AssignProperty(GameCore::Definition::Resource * resource, const GameCore::Definition::Technology * prereqTechReference);
};

} // namespace xp2::GameCore::Definition
