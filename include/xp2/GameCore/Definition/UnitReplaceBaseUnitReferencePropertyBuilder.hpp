#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class UnitReplaceBaseUnitReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::UnitReplaceBaseUnitReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x23256a0
    static const char * GetPropertySql();
    // XP2 declaration 0x23256b0
    static void AssignProperty(GameCore::Definition::UnitReplace * unitReplace, const GameCore::Definition::Unit * baseUnitReference);
};

} // namespace xp2::GameCore::Definition
