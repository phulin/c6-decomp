#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Strategy; }
namespace GameCore::Definition { class Strategy_Priority; }

#include "GameCore/Definition/CollectionPropertyBuilder.hpp"
#include "GameCore/Definition/DefinitionReferenceCollection.hpp"
#include "GameCore/Definition/Strategy_PriorityReferenceCollection.hpp"

namespace GameCore::Definition {

class StrategyPriorityCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::StrategyPriorityCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Strategy_Priority> > {
public:
    // XP2 declaration 0x23216b0
    static const char * GetPropertySql();
    // XP2 declaration 0x2321740
    static void AssignProperty(GameCore::Definition::Strategy * strategy, GameCore::Definition::Strategy_PriorityReferenceCollection && priorityCollection);
};

} // namespace GameCore::Definition
