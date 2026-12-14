#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class ExcludedGreatPersonClassTraitReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::ExcludedGreatPersonClassTraitReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x22928a0
    static const char * GetPropertySql();
    // XP2 declaration 0x22928e0
    static void AssignProperty(GameCore::Definition::ExcludedGreatPersonClass * excludedGreatPersonClass, const GameCore::Definition::Trait * traitReference);
};

} // namespace GameCore::Definition
