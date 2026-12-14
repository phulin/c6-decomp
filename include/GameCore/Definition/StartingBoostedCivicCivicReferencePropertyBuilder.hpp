#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class StartingBoostedCivicCivicReferencePropertyBuilder : public ScalerPropertyBuilder<StartingBoostedCivicCivicReferencePropertyBuilder> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::StartingBoostedCivic * startingBoostedCivic, const GameCore::Definition::Civic * civicReference);
};

} // namespace GameCore::Definition
