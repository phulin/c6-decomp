#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class StrategyPriorityCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<xp2::Type<"GameCore::Definition::StrategyPriorityCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Strategy_Priority>">> {
public:
    // XP2 declaration 0x23216b0
    static const char * GetPropertySql();
    // XP2 declaration 0x2321740
    static void AssignProperty(GameCore::Definition::Strategy * strategy, GameCore::Definition::Strategy_PriorityReferenceCollection && priorityCollection);
};

} // namespace xp2::GameCore::Definition
