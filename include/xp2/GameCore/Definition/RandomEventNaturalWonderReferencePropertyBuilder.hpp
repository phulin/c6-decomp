#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class RandomEventNaturalWonderReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::RandomEventNaturalWonderReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x229cef0
    static const char * GetPropertySql();
    // XP2 declaration 0x229cf00
    static void AssignProperty(GameCore::Definition::RandomEvent * randomEvent, const GameCore::Definition::Feature * naturalWonderReference);
};

} // namespace xp2::GameCore::Definition
