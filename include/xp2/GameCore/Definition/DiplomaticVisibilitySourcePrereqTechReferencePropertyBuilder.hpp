#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class DiplomaticVisibilitySourcePrereqTechReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::DiplomaticVisibilitySourcePrereqTechReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x228cd00
    static const char * GetPropertySql();
    // XP2 declaration 0x228cd10
    static void AssignProperty(GameCore::Definition::DiplomaticVisibilitySource * diplomaticVisibilitySource, const GameCore::Definition::Technology * prereqTechReference);
};

} // namespace xp2::GameCore::Definition
