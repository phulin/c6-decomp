#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class Feature_RemoveFeatureReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::Feature_RemoveFeatureReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x2293980
    static const char * GetPropertySql();
    // XP2 declaration 0x22939b0
    static void AssignProperty(GameCore::Definition::Feature_Remove * feature_Remove, const GameCore::Definition::Feature * featureReference);
};

} // namespace xp2::GameCore::Definition
