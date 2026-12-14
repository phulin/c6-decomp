#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class GreatPersonClassUnitReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::GreatPersonClassUnitReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x2295f30
    static const char * GetPropertySql();
    // XP2 declaration 0x2295f40
    static void AssignProperty(GameCore::Definition::GreatPersonClass * greatPersonClass, const GameCore::Definition::Unit * unitReference);
};

} // namespace xp2::GameCore::Definition
