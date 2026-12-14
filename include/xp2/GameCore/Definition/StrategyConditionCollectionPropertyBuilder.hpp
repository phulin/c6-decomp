#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class StrategyConditionCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<xp2::Type<"GameCore::Definition::StrategyConditionCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StrategyCondition>">> {
public:
    // XP2 declaration 0x2321330
    static const char * GetPropertySql();
    // XP2 declaration 0x23213c0
    static void AssignProperty(GameCore::Definition::Strategy * strategy, GameCore::Definition::StrategyConditionReferenceCollection && conditionCollection);
};

} // namespace xp2::GameCore::Definition
