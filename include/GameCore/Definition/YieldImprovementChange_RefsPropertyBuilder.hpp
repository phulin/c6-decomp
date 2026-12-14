#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class YieldImprovementChange_RefsPropertyBuilder : public CollectionPropertyBuilder<YieldImprovementChange_RefsPropertyBuilder, Improvement_BonusYieldChangeReferenceCollection> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::Yield * yield, GameCore::Definition::Improvement_BonusYieldChangeReferenceCollection && improvementChange_Refs);
};

} // namespace GameCore::Definition
