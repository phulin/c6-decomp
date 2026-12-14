#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class FeatureRemoveTechReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::FeatureRemoveTechReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x22931a0
    static const char * GetPropertySql();
    // XP2 declaration 0x22931b0
    static void AssignProperty(GameCore::Definition::Feature * feature, const GameCore::Definition::Technology * removeTechReference);
};

} // namespace xp2::GameCore::Definition
