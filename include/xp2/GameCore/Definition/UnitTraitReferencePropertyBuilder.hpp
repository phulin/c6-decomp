#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class UnitTraitReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::UnitTraitReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x2324900
    static const char * GetPropertySql();
    // XP2 declaration 0x2324910
    static void AssignProperty(GameCore::Definition::Unit * unit, const GameCore::Definition::Trait * traitReference);
};

} // namespace xp2::GameCore::Definition
