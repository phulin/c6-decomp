#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class ExcludedAdjacencyTraitReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::ExcludedAdjacencyTraitReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x22927f0
    static const char * GetPropertySql();
    // XP2 declaration 0x2292830
    static void AssignProperty(GameCore::Definition::ExcludedAdjacency * excludedAdjacency, const GameCore::Definition::Trait * traitReference);
};

} // namespace xp2::GameCore::Definition
