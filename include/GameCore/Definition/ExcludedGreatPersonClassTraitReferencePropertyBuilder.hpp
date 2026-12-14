#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class ExcludedGreatPersonClassTraitReferencePropertyBuilder : public ScalerPropertyBuilder<ExcludedGreatPersonClassTraitReferencePropertyBuilder> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::ExcludedGreatPersonClass * excludedGreatPersonClass, const GameCore::Definition::Trait * traitReference);
};

} // namespace GameCore::Definition
