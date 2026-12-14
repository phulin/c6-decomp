#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class StrategyYieldCollectionPropertyBuilder : public CollectionPropertyBuilder<StrategyYieldCollectionPropertyBuilder, Strategy_YieldPriorityReferenceCollection> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::Strategy * strategy, GameCore::Definition::Strategy_YieldPriorityReferenceCollection && yieldCollection);
};

} // namespace GameCore::Definition
