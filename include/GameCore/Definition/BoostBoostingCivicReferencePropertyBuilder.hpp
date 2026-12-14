#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class BoostBoostingCivicReferencePropertyBuilder : public ScalerPropertyBuilder<BoostBoostingCivicReferencePropertyBuilder> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::Boost * boost, const GameCore::Definition::Civic * boostingCivicReference);
};

} // namespace GameCore::Definition
