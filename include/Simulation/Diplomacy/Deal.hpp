#pragma once

#include "Simulation/Diplomacy/Types.hpp"

namespace GameCore::Diplomacy::Deal { struct Instance; class Manager; }
namespace Simulation::Deals { enum class Direction; }

namespace Simulation::Diplomacy {

[[nodiscard]] bool DealRequiresResponse(Int proposal);
[[nodiscard]] Id ConvertAIDiplomaticActionID(Id action);
GameCore::Diplomacy::Deal::Instance& AssignDeal(GameCore::Diplomacy::Deal::Instance& target, const GameCore::Diplomacy::Deal::Instance& source);
GameCore::Diplomacy::Deal::Instance* SetWorkingDeal(GameCore::Diplomacy::Deal::Manager&, Deals::Direction, Int first,
                               Int second, const GameCore::Diplomacy::Deal::Instance& source);

} // namespace Simulation::Diplomacy
