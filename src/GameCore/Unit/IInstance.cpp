#include "GameCore/Unit/IInstance.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Game/Initialization.hpp"

namespace GameCore::Unit {

// Linux XP2 RVA 0x2c1c590
// Linux XP2 RVA 0x2c1c630
IInstance::~IInstance() = default;
    /* XP2 assembly
    0x2c1c630: ud2
    */

// Linux XP2 RVA 0x2c1c760
bool Instance::IsAI(const Simulation::Initialization::Initializer& game) const {
    return !IsHuman(game);
}

} // namespace GameCore::Unit
