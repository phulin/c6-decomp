#include "GameCore/Formation/Movement.hpp"

namespace GameCore::Formation {

// Linux XP2 RVA 0x294b940
// Linux XP2 RVA 0x294b950
MovementPathFinder::~MovementPathFinder() = default;

// Linux XP2 RVA 0x2142ae0
Movement& Movement::GetInstance() {
    static Movement instance{{false, true}};
    return instance;
}

// Linux XP2 RVA 0x2945f30
Movement::~Movement() = default;

} // namespace GameCore::Formation
