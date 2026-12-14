#include "GameCore/Pathfinder/Instance.hpp"

namespace GameCore::Pathfinder {

// Linux XP2 RVA 0x2a50500
// Linux XP2 RVA 0x2a50570
Instance::~Instance() {
    UninitializeInstance();
}

} // namespace GameCore::Pathfinder
