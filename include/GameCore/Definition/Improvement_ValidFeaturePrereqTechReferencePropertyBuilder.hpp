#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class Improvement_ValidFeaturePrereqTechReferencePropertyBuilder : public ScalerPropertyBuilder<Improvement_ValidFeaturePrereqTechReferencePropertyBuilder> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::Improvement_ValidFeature * improvement_ValidFeature, const GameCore::Definition::Technology * prereqTechReference);
};

} // namespace GameCore::Definition
