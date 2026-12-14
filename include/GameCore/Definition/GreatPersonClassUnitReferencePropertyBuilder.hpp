#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class GreatPersonClassUnitReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::GreatPersonClassUnitReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x2295f30
    static const char * GetPropertySql();
    // XP2 declaration 0x2295f40
    static void AssignProperty(GameCore::Definition::GreatPersonClass * greatPersonClass, const GameCore::Definition::Unit * unitReference);
};

} // namespace GameCore::Definition
