#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class StrategyPriorityCollectionPropertyBuilder : public CollectionPropertyBuilder<StrategyPriorityCollectionPropertyBuilder, Strategy_PriorityReferenceCollection> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::Strategy * strategy, GameCore::Definition::Strategy_PriorityReferenceCollection && priorityCollection);
};

} // namespace GameCore::Definition
