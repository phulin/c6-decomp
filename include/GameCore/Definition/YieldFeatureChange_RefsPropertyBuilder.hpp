#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class YieldFeatureChange_RefsPropertyBuilder : public CollectionPropertyBuilder<YieldFeatureChange_RefsPropertyBuilder, Feature_YieldChangeReferenceCollection> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::Yield * yield, GameCore::Definition::Feature_YieldChangeReferenceCollection && featureChange_Refs);
};

} // namespace GameCore::Definition
