#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class UnitPrereqTechReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::UnitPrereqTechReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x2324490
    static const char * GetPropertySql();
    // XP2 declaration 0x23244a0
    static void AssignProperty(GameCore::Definition::Unit * unit, const GameCore::Definition::Technology * prereqTechReference);
};

} // namespace xp2::GameCore::Definition
