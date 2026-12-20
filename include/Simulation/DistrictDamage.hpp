#pragma once

#include <cstdint>

namespace GameCore::Player { struct ComponentID; }

namespace Simulation {

struct TurnDistrict;
struct CityEndEffects;

void SetDistrictDamage(TurnDistrict& district, std::uint32_t defense, std::int32_t value,
                       const GameCore::Player::ComponentID* component, CityEndEffects* effects);

} // namespace Simulation
