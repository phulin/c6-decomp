#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class UnitObsoleteTechReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::UnitObsoleteTechReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x23243d0
    static const char * GetPropertySql();
    // XP2 declaration 0x23243e0
    static void AssignProperty(GameCore::Definition::Unit * unit, const GameCore::Definition::Technology * obsoleteTechReference);
};

} // namespace xp2::GameCore::Definition
