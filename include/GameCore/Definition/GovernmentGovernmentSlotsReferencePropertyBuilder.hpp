#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class GovernmentGovernmentSlotsReferencePropertyBuilder : public CollectionPropertyBuilder<GovernmentGovernmentSlotsReferencePropertyBuilder, Government_SlotCountReferenceCollection> {
public:
    // XP2 declaration 0x22949a0
    static const char * GetPropertySql();
    // XP2 declaration 0x2294a50
    static void AssignProperty(GameCore::Definition::Government * government, GameCore::Definition::Government_SlotCountReferenceCollection && governmentSlotsReference);
};

} // namespace GameCore::Definition
