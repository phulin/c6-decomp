#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class StrategyYieldCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<xp2::Type<"GameCore::Definition::StrategyYieldCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Strategy_YieldPriority>">> {
public:
    // XP2 declaration 0x2321ac0
    static const char * GetPropertySql();
    // XP2 declaration 0x2321b50
    static void AssignProperty(GameCore::Definition::Strategy * strategy, GameCore::Definition::Strategy_YieldPriorityReferenceCollection && yieldCollection);
};

} // namespace xp2::GameCore::Definition
