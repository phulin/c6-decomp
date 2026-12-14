#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class UnitObsoleteCivicReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::UnitObsoleteCivicReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x23243a0
    static const char * GetPropertySql();
    // XP2 declaration 0x23243b0
    static void AssignProperty(GameCore::Definition::Unit * unit, const GameCore::Definition::Civic * obsoleteCivicReference);
};

} // namespace xp2::GameCore::Definition
