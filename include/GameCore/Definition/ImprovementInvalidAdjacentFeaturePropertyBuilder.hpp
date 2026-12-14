#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class ImprovementInvalidAdjacentFeaturePropertyBuilder : public CollectionPropertyBuilder<ImprovementInvalidAdjacentFeaturePropertyBuilder, Improvement_InvalidAdjacentFeatureReferenceCollection> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::Improvement * improvement, GameCore::Definition::Improvement_InvalidAdjacentFeatureReferenceCollection && invalidAdjacentFeature);
};

} // namespace GameCore::Definition
