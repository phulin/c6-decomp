#pragma once

#include "xp2/types.hpp"

namespace xp2::GameEffects {

class CollectionParameters {
public:
    // XP2 declaration 0x241b730
    CollectionParameters(GameEffects::Instance & gameEffects, GameEffects::ModifierObjectReference owner);
    // XP2 declaration 0x241b750
    ~CollectionParameters();
private:
    xp2::Type<"GameEffects::Instance &"> GameEffects;  // 0x0
    GameEffects::ModifierObjectReference Owner;  // 0x8
};

} // namespace xp2::GameEffects
