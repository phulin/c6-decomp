#pragma once

#include "xp2/types.hpp"
#include <vector>

namespace GameCore::Congress::Reflection {

class Constants1 {
public:
    // XP2 declaration 0x280d0e0
    Constants1();
    // XP2 declaration 0x280d100
    ~Constants1();
private:
    GameCore::PlayerTypes m_eTarget;  // 0x0
    std::vector<GameCore::PolicyTypes> m_AvailableResolutions;  // 0x8
};

} // namespace GameCore::Congress::Reflection
