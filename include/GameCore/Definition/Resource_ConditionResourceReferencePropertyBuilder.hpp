#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class Resource_ConditionResourceReferencePropertyBuilder : public ScalerPropertyBuilder<Resource_ConditionResourceReferencePropertyBuilder> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::Resource_Condition * resource_Condition, const GameCore::Definition::Resource * resourceReference);
};

} // namespace GameCore::Definition
