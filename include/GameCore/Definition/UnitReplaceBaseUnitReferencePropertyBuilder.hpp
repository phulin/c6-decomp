#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class UnitReplaceBaseUnitReferencePropertyBuilder : public ScalerPropertyBuilder<UnitReplaceBaseUnitReferencePropertyBuilder> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::UnitReplace * unitReplace, const GameCore::Definition::Unit * baseUnitReference);
};

} // namespace GameCore::Definition
