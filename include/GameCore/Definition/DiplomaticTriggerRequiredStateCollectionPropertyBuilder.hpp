#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class DiplomaticTriggerRequiredStateCollectionPropertyBuilder : public CollectionPropertyBuilder<DiplomaticTriggerRequiredStateCollectionPropertyBuilder, DiplomaticStateReferenceCollection> {
public:
    // XP2 declaration 0x228ca40
    static const char * GetPropertySql();
    // XP2 declaration 0x228ca80
    static void AssignProperty(GameCore::Definition::DiplomaticTrigger * diplomaticTrigger, GameCore::Definition::DiplomaticStateReferenceCollection && requiredStateCollection);
};

} // namespace GameCore::Definition
