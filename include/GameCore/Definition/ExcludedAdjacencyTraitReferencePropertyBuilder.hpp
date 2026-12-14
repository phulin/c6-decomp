#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class ExcludedAdjacencyTraitReferencePropertyBuilder : public ScalerPropertyBuilder<ExcludedAdjacencyTraitReferencePropertyBuilder> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::ExcludedAdjacency * excludedAdjacency, const GameCore::Definition::Trait * traitReference);
};

} // namespace GameCore::Definition
