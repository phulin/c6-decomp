#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class DiplomaticVisibilitySource_XP1TradePostTraitReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::DiplomaticVisibilitySource_XP1TradePostTraitReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x228cd60
    static const char * GetPropertySql();
    // XP2 declaration 0x228cda0
    static void AssignProperty(GameCore::Definition::DiplomaticVisibilitySource_XP1 * diplomaticVisibilitySource_XP1, const GameCore::Definition::Trait * tradePostTraitReference);
};

} // namespace xp2::GameCore::Definition
