#pragma once
#include "GameEffects/CollectionParameters.hpp"
#include "GameEffects/Instance.hpp"
namespace GameEffects {
inline CollectionParameters::CollectionParameters(GameEffects::Instance & gameEffects, GameEffects::ModifierObjectReference owner)
    : GameEffects(gameEffects), Owner(std::move(owner)) {}
}
