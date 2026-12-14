#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class Improvement_BonusYieldChangeImprovementReferencePropertyBuilder : public ScalerPropertyBuilder<Improvement_BonusYieldChangeImprovementReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2298a30
    static const char * GetPropertySql();
    // XP2 declaration 0x2298a60
    static void AssignProperty(GameCore::Definition::Improvement_BonusYieldChange * improvement_BonusYieldChange, const GameCore::Definition::Improvement * improvementReference);
};

} // namespace GameCore::Definition
