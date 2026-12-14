#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class UnitPrereqTechReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::UnitPrereqTechReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x2324490
    static const char * GetPropertySql();
    // XP2 declaration 0x23244a0
    static void AssignProperty(GameCore::Definition::Unit * unit, const GameCore::Definition::Technology * prereqTechReference);
};

} // namespace GameCore::Definition
