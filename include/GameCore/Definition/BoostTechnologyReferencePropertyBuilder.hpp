#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class BoostTechnologyReferencePropertyBuilder : public ScalerPropertyBuilder<BoostTechnologyReferencePropertyBuilder> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::Boost * boost, const GameCore::Definition::Technology * technologyReference);
};

} // namespace GameCore::Definition
