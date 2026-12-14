#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class StrategyConditionCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<xp2::Type<"GameCore::Definition::StrategyConditionCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StrategyCondition>">> {
public:
    // XP2 declaration 0x2321330
    static const char * GetPropertySql();
    // XP2 declaration 0x23213c0
    static void AssignProperty(GameCore::Definition::Strategy * strategy, GameCore::Definition::StrategyConditionReferenceCollection && conditionCollection);
};

} // namespace GameCore::Definition
