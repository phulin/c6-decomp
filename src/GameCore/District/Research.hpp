#pragma once

namespace GameCore::Game { struct Techs; struct Culture; }
namespace GameCore::Player { struct Instance; }

namespace Simulation {

const GameCore::Game::Techs* DistrictTechRules(const GameCore::Player::Instance& player);
const GameCore::Game::Culture* DistrictCivicRules(const GameCore::Player::Instance& player);

} // namespace Simulation
