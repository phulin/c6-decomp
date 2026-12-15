#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Game/StartingGrants.hpp"

namespace Simulation {
struct CityTraining;
struct PlayerUnitProduction;
namespace UnitOwner { struct Manager; }
}

namespace GameCore::Unit::Upgrade { struct Manager; }
namespace GameCore::Unit { struct Manager; }

namespace Simulation::UnitProgression {

using Initialization::Id;
using Initialization::Hash;
using Initialization::GrantPlayer;
using Unit = GameCore::Unit::Instance;

[[nodiscard]] const GameCore::Player::Instance* GetPlayer(const GameCore::Unit::Experience&, const Initialization::Initializer&);
[[nodiscard]] GameCore::Player::Instance* EditPlayer(GameCore::Unit::Experience&, Initialization::Initializer&);
[[nodiscard]] GameCore::Unit::Experience& EditExperience(Initialization::StartingGrants&, Unit&);
[[nodiscard]] GameCore::Unit::Religion& EditReligion(Unit&);
[[nodiscard]] Id GetInitialLevel(const Initialization::UnitType&);
[[nodiscard]] Id NameToMilitaryFormationType(Hash);

}
