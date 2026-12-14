#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class FeatureAdjacentYieldsPropertyBuilder : public CollectionPropertyBuilder<FeatureAdjacentYieldsPropertyBuilder, Feature_AdjacentYieldReferenceCollection> {
public:
    // XP2 declaration 0x2292a40
    static const char * GetPropertySql();
    // XP2 declaration 0x2292ad0
    static void AssignProperty(GameCore::Definition::Feature * feature, GameCore::Definition::Feature_AdjacentYieldReferenceCollection && adjacentYields);
};

} // namespace GameCore::Definition
