#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class Resource_YieldChangeYieldReferencePropertyBuilder : public ScalerPropertyBuilder<Resource_YieldChangeYieldReferencePropertyBuilder> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::Resource_YieldChange * resource_YieldChange, const GameCore::Definition::Yield * yieldReference);
};

} // namespace GameCore::Definition
