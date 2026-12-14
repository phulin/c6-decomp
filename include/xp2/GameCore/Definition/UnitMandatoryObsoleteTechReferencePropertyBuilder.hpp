#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class UnitMandatoryObsoleteTechReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::UnitMandatoryObsoleteTechReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x2324370
    static const char * GetPropertySql();
    // XP2 declaration 0x2324380
    static void AssignProperty(GameCore::Definition::Unit * unit, const GameCore::Definition::Technology * mandatoryObsoleteTechReference);
};

} // namespace xp2::GameCore::Definition
