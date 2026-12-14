#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class BoostImprovementReferencePropertyBuilder : public ScalerPropertyBuilder<BoostImprovementReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2284470
    static const char * GetPropertySql();
    // XP2 declaration 0x2284480
    static void AssignProperty(GameCore::Definition::Boost * boost, const GameCore::Definition::Improvement * improvementReference);
};

} // namespace GameCore::Definition
