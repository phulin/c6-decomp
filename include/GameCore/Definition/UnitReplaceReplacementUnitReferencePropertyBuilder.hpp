#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class UnitReplaceReplacementUnitReferencePropertyBuilder : public ScalerPropertyBuilder<UnitReplaceReplacementUnitReferencePropertyBuilder> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::UnitReplace * unitReplace, const GameCore::Definition::Unit * replacementUnitReference);
};

} // namespace GameCore::Definition
