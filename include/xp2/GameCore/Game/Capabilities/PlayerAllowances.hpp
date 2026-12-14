#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Game::Capabilities {

class PlayerAllowances {
public:
    // XP2 declaration 0x290df70
    ~PlayerAllowances();
private:
    xp2::Type<"std::__1::vector<GameCore::AllowanceTypes, std::__1::allocator<GameCore::AllowanceTypes> >"> m_aAllowances;  // 0x0
};

} // namespace xp2::GameCore::Game::Capabilities
