#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class StartingCivicCivicReferencePropertyBuilder : public ScalerPropertyBuilder<StartingCivicCivicReferencePropertyBuilder> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::StartingCivic * startingCivic, const GameCore::Definition::Civic * civicReference);
};

} // namespace GameCore::Definition
