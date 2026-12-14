#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class FeatureYieldChangesPropertyBuilder : public CollectionPropertyBuilder<FeatureYieldChangesPropertyBuilder, Feature_YieldChangeReferenceCollection> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::Feature * feature, GameCore::Definition::Feature_YieldChangeReferenceCollection && yieldChanges);
};

} // namespace GameCore::Definition
