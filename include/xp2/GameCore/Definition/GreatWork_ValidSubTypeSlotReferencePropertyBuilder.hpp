#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class GreatWork_ValidSubTypeSlotReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::GreatWork_ValidSubTypeSlotReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x2296960
    static const char * GetPropertySql();
    // XP2 declaration 0x22969c0
    static void AssignProperty(GameCore::Definition::GreatWork_ValidSubType * greatWork_ValidSubType, const GameCore::Definition::GreatWorkSlotType * slotReference);
};

} // namespace xp2::GameCore::Definition
