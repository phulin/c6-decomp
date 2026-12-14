#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class DiplomaticVisibilitySource_XP1TradePostTraitReferencePropertyBuilder : public ScalerPropertyBuilder<DiplomaticVisibilitySource_XP1TradePostTraitReferencePropertyBuilder> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::DiplomaticVisibilitySource_XP1 * diplomaticVisibilitySource_XP1, const GameCore::Definition::Trait * tradePostTraitReference);
};

} // namespace GameCore::Definition
