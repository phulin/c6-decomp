#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class Government_SlotCountSlotReferencePropertyBuilder : public ScalerPropertyBuilder<Government_SlotCountSlotReferencePropertyBuilder> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::Government_SlotCount * government_SlotCount, const GameCore::Definition::GovernmentSlot * slotReference);
};

} // namespace GameCore::Definition
