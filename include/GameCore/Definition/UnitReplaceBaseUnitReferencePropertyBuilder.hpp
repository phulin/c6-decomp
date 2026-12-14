#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class UnitReplaceBaseUnitReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::UnitReplaceBaseUnitReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x23256a0
    static const char * GetPropertySql();
    // XP2 declaration 0x23256b0
    static void AssignProperty(GameCore::Definition::UnitReplace * unitReplace, const GameCore::Definition::Unit * baseUnitReference);
};

} // namespace GameCore::Definition
