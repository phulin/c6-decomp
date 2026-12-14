#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::GameEras::Reflection {

class PlayerChoices1 {
public:
    // XP2 declaration 0x274c4a0
    PlayerChoices1();
    // XP2 declaration 0x274c510
    GameCore::GameEras::Reflection::PlayerChoices1 & operator=(const GameCore::GameEras::Reflection::PlayerChoices1 &);
    // XP2 declaration 0x274c550
    ~PlayerChoices1();
    // XP2 declaration 0x274c610
    bool operator!=(const GameCore::GameEras::Reflection::PlayerChoices1 & rhs) const;
    // XP2 declaration 0x274c7a0
    bool operator==(const GameCore::GameEras::Reflection::PlayerChoices1 & rhs) const;
private:
    xp2::Type<"eastl::vector<GameCore::CommemorationTypes, eastl::allocator>"> vCommemorateOptions;  // 0x0
    xp2::Type<"eastl::vector<int, eastl::allocator>"> vComplimentOptions;  // 0x20
    xp2::Type<"eastl::vector<GameCore::CommemorationTypes, eastl::allocator>"> vActiveCommemorations;  // 0x40
    int iNumAllowedCommemorations;  // 0x60
};

} // namespace xp2::GameCore::GameEras::Reflection
