#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class YieldImprovementChange_RefsPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<xp2::Type<"GameCore::Definition::YieldImprovementChange_RefsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_BonusYieldChange>">> {
public:
    // XP2 declaration 0x2325840
    static const char * GetPropertySql();
    // XP2 declaration 0x2325850
    static void AssignProperty(GameCore::Definition::Yield * yield, GameCore::Definition::Improvement_BonusYieldChangeReferenceCollection && improvementChange_Refs);
};

} // namespace xp2::GameCore::Definition
