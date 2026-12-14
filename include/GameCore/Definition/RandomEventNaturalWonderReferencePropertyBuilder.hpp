#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class RandomEventNaturalWonderReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::RandomEventNaturalWonderReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x229cef0
    static const char * GetPropertySql();
    // XP2 declaration 0x229cf00
    static void AssignProperty(GameCore::Definition::RandomEvent * randomEvent, const GameCore::Definition::Feature * naturalWonderReference);
};

} // namespace GameCore::Definition
