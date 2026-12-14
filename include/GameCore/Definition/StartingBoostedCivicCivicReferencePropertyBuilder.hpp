#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class StartingBoostedCivicCivicReferencePropertyBuilder : public ScalerPropertyBuilder<StartingBoostedCivicCivicReferencePropertyBuilder> {
public:
    // XP2 declaration 0x23210f0
    static const char * GetPropertySql();
    // XP2 declaration 0x2321100
    static void AssignProperty(GameCore::Definition::StartingBoostedCivic * startingBoostedCivic, const GameCore::Definition::Civic * civicReference);
};

} // namespace GameCore::Definition
