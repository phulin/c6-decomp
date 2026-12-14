#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class Feature_RemoveFeatureReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::Feature_RemoveFeatureReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x2293980
    static const char * GetPropertySql();
    // XP2 declaration 0x22939b0
    static void AssignProperty(GameCore::Definition::Feature_Remove * feature_Remove, const GameCore::Definition::Feature * featureReference);
};

} // namespace GameCore::Definition
