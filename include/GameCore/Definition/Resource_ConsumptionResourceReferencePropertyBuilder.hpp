#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class Resource_ConsumptionResourceReferencePropertyBuilder : public ScalerPropertyBuilder<Resource_ConsumptionResourceReferencePropertyBuilder> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::Resource_Consumption * resource_Consumption, const GameCore::Definition::Resource * resourceReference);
};

} // namespace GameCore::Definition
