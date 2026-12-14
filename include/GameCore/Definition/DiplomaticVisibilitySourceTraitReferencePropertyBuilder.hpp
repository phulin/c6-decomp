#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class DiplomaticVisibilitySourceTraitReferencePropertyBuilder : public ScalerPropertyBuilder<DiplomaticVisibilitySourceTraitReferencePropertyBuilder> {
public:
    // XP2 declaration 0x228cd30
    static const char * GetPropertySql();
    // XP2 declaration 0x228cd40
    static void AssignProperty(GameCore::Definition::DiplomaticVisibilitySource * diplomaticVisibilitySource, const GameCore::Definition::Trait * traitReference);
};

} // namespace GameCore::Definition
