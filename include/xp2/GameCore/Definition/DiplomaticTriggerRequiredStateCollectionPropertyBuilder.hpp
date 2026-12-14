#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class DiplomaticTriggerRequiredStateCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<xp2::Type<"GameCore::Definition::DiplomaticTriggerRequiredStateCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticState>">> {
public:
    // XP2 declaration 0x228ca40
    static const char * GetPropertySql();
    // XP2 declaration 0x228ca80
    static void AssignProperty(GameCore::Definition::DiplomaticTrigger * diplomaticTrigger, GameCore::Definition::DiplomaticStateReferenceCollection && requiredStateCollection);
};

} // namespace xp2::GameCore::Definition
