#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Strategy; }
namespace GameCore::Definition { class Strategy_YieldPriority; }

#include "GameCore/Definition/CollectionPropertyBuilder.hpp"
#include "GameCore/Definition/DefinitionReferenceCollection.hpp"
#include "GameCore/Definition/Strategy_YieldPriorityReferenceCollection.hpp"

namespace GameCore::Definition {

class StrategyYieldCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::StrategyYieldCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Strategy_YieldPriority> > {
public:
    // XP2 declaration 0x2321ac0
    static const char * GetPropertySql();
    // XP2 declaration 0x2321b50
    static void AssignProperty(GameCore::Definition::Strategy * strategy, GameCore::Definition::Strategy_YieldPriorityReferenceCollection && yieldCollection);
};

} // namespace GameCore::Definition
