#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class GreatWorkSlotType; }
namespace GameCore::Definition { class GreatWork_ValidSubType; }

#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class GreatWork_ValidSubTypeSlotReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::GreatWork_ValidSubTypeSlotReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2296960
    static const char * GetPropertySql();
    // XP2 declaration 0x22969c0
    static void AssignProperty(GameCore::Definition::GreatWork_ValidSubType * greatWork_ValidSubType, const GameCore::Definition::GreatWorkSlotType * slotReference);
};

} // namespace GameCore::Definition
