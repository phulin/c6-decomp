#pragma once

#include "XP2/Types.hpp"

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
