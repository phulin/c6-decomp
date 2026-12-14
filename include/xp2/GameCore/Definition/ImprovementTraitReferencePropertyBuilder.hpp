#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class ImprovementTraitReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::ImprovementTraitReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x22977a0
    static const char * GetPropertySql();
    // XP2 declaration 0x22977b0
    static void AssignProperty(GameCore::Definition::Improvement * improvement, const GameCore::Definition::Trait * traitReference);
};

} // namespace xp2::GameCore::Definition
