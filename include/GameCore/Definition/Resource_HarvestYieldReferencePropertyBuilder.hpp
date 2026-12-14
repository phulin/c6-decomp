#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class Resource_HarvestYieldReferencePropertyBuilder : public ScalerPropertyBuilder<Resource_HarvestYieldReferencePropertyBuilder> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::Resource_Harvest * resource_Harvest, const GameCore::Definition::Yield * yieldReference);
};

} // namespace GameCore::Definition
