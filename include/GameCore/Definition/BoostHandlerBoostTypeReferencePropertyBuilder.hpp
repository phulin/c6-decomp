#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class BoostHandlerBoostTypeReferencePropertyBuilder : public ScalerPropertyBuilder<BoostHandlerBoostTypeReferencePropertyBuilder> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::BoostHandler * boostHandler, const GameCore::Definition::BoostName * boostTypeReference);
};

} // namespace GameCore::Definition
