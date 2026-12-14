#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class StartingBoostedCivicCivicReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::StartingBoostedCivicCivicReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x23210f0
    static const char * GetPropertySql();
    // XP2 declaration 0x2321100
    static void AssignProperty(GameCore::Definition::StartingBoostedCivic * startingBoostedCivic, const GameCore::Definition::Civic * civicReference);
};

} // namespace xp2::GameCore::Definition
