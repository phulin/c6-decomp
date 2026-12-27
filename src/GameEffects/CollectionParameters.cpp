#include "GameEffects/CollectionParameters.hpp"
#include "GameEffects/Instance.hpp"

namespace GameEffects {

// Linux XP2 RVA 0x241b730
CollectionParameters::CollectionParameters(GameEffects::Instance & gameEffects, GameEffects::ModifierObjectReference owner)
    : GameEffects(gameEffects), Owner(std::move(owner)) {}

} // namespace GameEffects
