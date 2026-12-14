#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Congress::Reflection {

class Constants1 {
public:
    // XP2 declaration 0x280d0e0
    Constants1();
    // XP2 declaration 0x280d100
    ~Constants1();
private:
    GameCore::PlayerTypes m_eTarget;  // 0x0
    xp2::Type<"Types::Vector<GameCore::PolicyTypes, Types::LinearAlloc::Default<1, 0> >"> m_AvailableResolutions;  // 0x8
};

} // namespace xp2::GameCore::Congress::Reflection
