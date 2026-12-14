#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class GreatWorkGreatPersonReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::GreatWorkGreatPersonReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x22964a0
    static const char * GetPropertySql();
    // XP2 declaration 0x22964b0
    static void AssignProperty(GameCore::Definition::GreatWork * greatWork, const GameCore::Definition::GreatPersonIndividual * greatPersonReference);
};

} // namespace xp2::GameCore::Definition
