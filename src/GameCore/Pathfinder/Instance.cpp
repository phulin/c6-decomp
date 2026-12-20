#include "GameCore/Pathfinder/Instance.hpp"

namespace GameCore::Pathfinder {

// Linux XP2 RVA 0x2a50500
// Linux XP2 RVA 0x2a50570
Instance::~Instance() {
    UninitializeInstance();
}

// Linux XP2 RVA 0x2a53e80
// Linux XP2 RVA 0x2a53ec0
TwoLayer::~TwoLayer() {
    Uninitialize();
}

} // namespace GameCore::Pathfinder
