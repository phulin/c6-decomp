#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class ImprovementTraitReferencePropertyBuilder : public ScalerPropertyBuilder<ImprovementTraitReferencePropertyBuilder> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::Improvement * improvement, const GameCore::Definition::Trait * traitReference);
};

} // namespace GameCore::Definition
