#pragma once

#include "Libraries.hpp"

#include "GameCore/BeliefTypes.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "GameCore/ReligionTypes.hpp"

namespace GameEffects {

using BeliefReference = std::tuple<GameCore::BeliefTypes, std::tuple<GameCore::PlayerTypes, GameCore::ReligionTypes> >;

} // namespace GameEffects
