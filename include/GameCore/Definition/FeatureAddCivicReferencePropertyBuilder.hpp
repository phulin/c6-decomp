#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class FeatureAddCivicReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::FeatureAddCivicReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x2292990
    static const char * GetPropertySql();
    // XP2 declaration 0x22929c0
    static void AssignProperty(GameCore::Definition::Feature * feature, const GameCore::Definition::Civic * addCivicReference);
};

} // namespace GameCore::Definition
