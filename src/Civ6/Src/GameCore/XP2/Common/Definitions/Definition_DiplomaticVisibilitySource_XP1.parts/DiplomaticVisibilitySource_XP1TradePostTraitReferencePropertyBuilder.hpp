#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class DiplomaticVisibilitySource_XP1; }
namespace GameCore::Definition { class Trait; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

namespace GameCore::Definition {

class DiplomaticVisibilitySource_XP1TradePostTraitReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::DiplomaticVisibilitySource_XP1TradePostTraitReferencePropertyBuilder> {
public:
    // XP2 declaration 0x228cd60
    static const char * GetPropertySql();
    // XP2 declaration 0x228cda0
    static void AssignProperty(GameCore::Definition::DiplomaticVisibilitySource_XP1 * diplomaticVisibilitySource_XP1, const GameCore::Definition::Trait * tradePostTraitReference);
};

} // namespace GameCore::Definition
