#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class FeatureAddCivicReferencePropertyBuilder : public ScalerPropertyBuilder<FeatureAddCivicReferencePropertyBuilder> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::Feature * feature, const GameCore::Definition::Civic * addCivicReference);
};

} // namespace GameCore::Definition
