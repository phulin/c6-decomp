#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class GovernmentGovernmentSlotsReferencePropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<xp2::Type<"GameCore::Definition::GovernmentGovernmentSlotsReferencePropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Government_SlotCount>">> {
public:
    // XP2 declaration 0x22949a0
    static const char * GetPropertySql();
    // XP2 declaration 0x2294a50
    static void AssignProperty(GameCore::Definition::Government * government, GameCore::Definition::Government_SlotCountReferenceCollection && governmentSlotsReference);
};

} // namespace xp2::GameCore::Definition
