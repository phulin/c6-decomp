#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class DiplomaticTriggerRequiredStateCollectionPropertyBuilder : public CollectionPropertyBuilder<DiplomaticTriggerRequiredStateCollectionPropertyBuilder, DiplomaticStateReferenceCollection> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::DiplomaticTrigger * diplomaticTrigger, GameCore::Definition::DiplomaticStateReferenceCollection && requiredStateCollection);
};

} // namespace GameCore::Definition
