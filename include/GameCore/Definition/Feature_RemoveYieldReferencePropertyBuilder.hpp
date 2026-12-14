#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class Feature_RemoveYieldReferencePropertyBuilder : public ScalerPropertyBuilder<Feature_RemoveYieldReferencePropertyBuilder> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::Feature_Remove * feature_Remove, const GameCore::Definition::Yield * yieldReference);
};

} // namespace GameCore::Definition
