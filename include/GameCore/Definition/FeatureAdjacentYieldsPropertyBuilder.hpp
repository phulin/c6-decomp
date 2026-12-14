#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class FeatureAdjacentYieldsPropertyBuilder : public CollectionPropertyBuilder<FeatureAdjacentYieldsPropertyBuilder, Feature_AdjacentYieldReferenceCollection> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::Feature * feature, GameCore::Definition::Feature_AdjacentYieldReferenceCollection && adjacentYields);
};

} // namespace GameCore::Definition
