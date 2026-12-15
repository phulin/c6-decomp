#pragma once

#include "Simulation/Religion/Types.hpp"

namespace GameCore::Unit { struct Instance; }
namespace Simulation::Requirements { template<class... Args> class Signal; }

namespace Simulation::Religion {

using GreatPersonActivated = Requirements::Signal<const GameCore::Unit::Instance*, Id>;

}
