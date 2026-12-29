#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class Improvement; }
namespace GameCore::Definition { class Improvement_YieldChange; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

namespace GameCore::Definition {

class Improvement_YieldChangeImprovementReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Improvement_YieldChangeImprovementReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2298fc0
    static const char * GetPropertySql();
    // XP2 declaration 0x2298ff0
    static void AssignProperty(GameCore::Definition::Improvement_YieldChange * improvement_YieldChange, const GameCore::Definition::Improvement * improvementReference);
};

} // namespace GameCore::Definition
