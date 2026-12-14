#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class UnitMandatoryObsoleteCivicReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::UnitMandatoryObsoleteCivicReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x2324340
    static const char * GetPropertySql();
    // XP2 declaration 0x2324350
    static void AssignProperty(GameCore::Definition::Unit * unit, const GameCore::Definition::Civic * mandatoryObsoleteCivicReference);
};

} // namespace xp2::GameCore::Definition
