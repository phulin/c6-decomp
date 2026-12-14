#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class ImprovementInvalidAdjacentFeaturePropertyBuilder : public CollectionPropertyBuilder<ImprovementInvalidAdjacentFeaturePropertyBuilder, Improvement_InvalidAdjacentFeatureReferenceCollection> {
public:
    // XP2 declaration 0x2297390
    static const char * GetPropertySql();
    // XP2 declaration 0x2297420
    static void AssignProperty(GameCore::Definition::Improvement * improvement, GameCore::Definition::Improvement_InvalidAdjacentFeatureReferenceCollection && invalidAdjacentFeature);
};

} // namespace GameCore::Definition
