#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class UnitReplaceReplacementUnitReferencePropertyBuilder : public ScalerPropertyBuilder<UnitReplaceReplacementUnitReferencePropertyBuilder> {
public:
    // XP2 declaration 0x23256d0
    static const char * GetPropertySql();
    // XP2 declaration 0x23256e0
    static void AssignProperty(GameCore::Definition::UnitReplace * unitReplace, const GameCore::Definition::Unit * replacementUnitReference);
};

} // namespace GameCore::Definition
