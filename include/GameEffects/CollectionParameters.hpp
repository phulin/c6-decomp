#pragma once

#include "xp2/types.hpp"

namespace GameEffects {

class CollectionParameters {
public:
    CollectionParameters(GameEffects::Instance& gameEffects,
                         GameEffects::ModifierObjectReference owner);
    ~CollectionParameters();

    GameEffects::Instance& GameEffects;
    GameEffects::ModifierObjectReference Owner;
};

} // namespace GameEffects
