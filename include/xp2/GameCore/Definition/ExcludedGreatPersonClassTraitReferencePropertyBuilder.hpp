#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class ExcludedGreatPersonClassTraitReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::ExcludedGreatPersonClassTraitReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x22928a0
    static const char * GetPropertySql();
    // XP2 declaration 0x22928e0
    static void AssignProperty(GameCore::Definition::ExcludedGreatPersonClass * excludedGreatPersonClass, const GameCore::Definition::Trait * traitReference);
};

} // namespace xp2::GameCore::Definition
