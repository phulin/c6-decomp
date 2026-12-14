#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class YieldImprovementChange_RefsPropertyBuilder : public CollectionPropertyBuilder<YieldImprovementChange_RefsPropertyBuilder, Improvement_BonusYieldChangeReferenceCollection> {
public:
    // XP2 declaration 0x2325840
    static const char * GetPropertySql();
    // XP2 declaration 0x2325850
    static void AssignProperty(GameCore::Definition::Yield * yield, GameCore::Definition::Improvement_BonusYieldChangeReferenceCollection && improvementChange_Refs);
};

} // namespace GameCore::Definition
