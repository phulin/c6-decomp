#pragma once

#include <string>

namespace GameCore::Player { class CityID; }
namespace Simulation::Modifiers::Events {

struct Objects;
std::string RouteName(const Objects&, const GameCore::Player::CityID&, const GameCore::Player::CityID&,
                      const char* suffix, const char* missing);

} // namespace Simulation::Modifiers::Events
