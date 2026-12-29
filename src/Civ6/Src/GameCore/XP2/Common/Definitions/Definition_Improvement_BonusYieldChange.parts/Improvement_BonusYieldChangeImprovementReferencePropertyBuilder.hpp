#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class Improvement; }
namespace GameCore::Definition { class Improvement_BonusYieldChange; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

namespace GameCore::Definition {

class Improvement_BonusYieldChangeImprovementReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Improvement_BonusYieldChangeImprovementReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2298a30
    static const char * GetPropertySql();
    // XP2 declaration 0x2298a60
    static void AssignProperty(GameCore::Definition::Improvement_BonusYieldChange * improvement_BonusYieldChange, const GameCore::Definition::Improvement * improvementReference);
};

} // namespace GameCore::Definition
