#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class ScoringCategory; }
namespace GameCore::Definition { class ScoringLineItem; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

namespace GameCore::Definition {

class ScoringLineItemCategoryReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::ScoringLineItemCategoryReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2320ec0
    static const char * GetPropertySql();
    // XP2 declaration 0x2320f20
    static void AssignProperty(GameCore::Definition::ScoringLineItem * scoringLineItem, const GameCore::Definition::ScoringCategory * categoryReference);
};

} // namespace GameCore::Definition
