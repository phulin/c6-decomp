#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class DiplomaticVisibilitySourceTraitReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::DiplomaticVisibilitySourceTraitReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x228cd30
    static const char * GetPropertySql();
    // XP2 declaration 0x228cd40
    static void AssignProperty(GameCore::Definition::DiplomaticVisibilitySource * diplomaticVisibilitySource, const GameCore::Definition::Trait * traitReference);
};

} // namespace xp2::GameCore::Definition
