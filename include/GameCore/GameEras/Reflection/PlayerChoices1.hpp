#pragma once

#include "xp2/types.hpp"

#include <EASTL/vector.h>

namespace GameCore::GameEras::Reflection {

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
    eastl::vector<GameCore::CommemorationTypes> vCommemorateOptions;  // 0x0
    eastl::vector<int> vComplimentOptions;  // 0x20
    eastl::vector<GameCore::CommemorationTypes> vActiveCommemorations;  // 0x40
    int iNumAllowedCommemorations;  // 0x60
};

} // namespace GameCore::GameEras::Reflection
