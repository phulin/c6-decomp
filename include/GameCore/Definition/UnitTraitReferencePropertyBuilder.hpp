#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class UnitTraitReferencePropertyBuilder : public ScalerPropertyBuilder<UnitTraitReferencePropertyBuilder> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::Unit * unit, const GameCore::Definition::Trait * traitReference);
};

} // namespace GameCore::Definition
