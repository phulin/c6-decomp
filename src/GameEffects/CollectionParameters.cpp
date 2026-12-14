#include "GameEffects/CollectionParameters.hpp"

#include <utility>

namespace GameEffects {

// Linux XP2 RVA 0x241b730
CollectionParameters::CollectionParameters(GameEffects::Instance& gameEffects,
                                           GameEffects::ModifierObjectReference owner)
    : GameEffects(gameEffects), Owner(std::move(owner)) {}

// Linux XP2 RVA 0x241b750
CollectionParameters::~CollectionParameters() = default;

} // namespace GameEffects
