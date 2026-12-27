#pragma once

#include "Libraries.hpp"

namespace GameEffects { class Instance; }

#include "GameEffects/ModifierObjectReference.hpp"

namespace GameEffects {

struct CollectionParameters {
    GameEffects::Instance & GameEffects;
    GameEffects::ModifierObjectReference Owner;
    // XP2 declaration 0x241b730
    CollectionParameters(GameEffects::Instance & gameEffects, GameEffects::ModifierObjectReference owner);
};

} // namespace GameEffects
