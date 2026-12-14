#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class UnitMandatoryObsoleteTechReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::UnitMandatoryObsoleteTechReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x2324370
    static const char * GetPropertySql();
    // XP2 declaration 0x2324380
    static void AssignProperty(GameCore::Definition::Unit * unit, const GameCore::Definition::Technology * mandatoryObsoleteTechReference);
};

} // namespace GameCore::Definition
