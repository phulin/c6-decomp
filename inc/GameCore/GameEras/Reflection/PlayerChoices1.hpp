#pragma once

#include "Libraries.hpp"

#include "GameCore/CommemorationTypes.hpp"

namespace GameCore::GameEras::Reflection {

struct PlayerChoices1 {
    eastl::vector<GameCore::CommemorationTypes, eastl::allocator> vCommemorateOptions;
    eastl::vector<int, eastl::allocator> vComplimentOptions;
    eastl::vector<GameCore::CommemorationTypes, eastl::allocator> vActiveCommemorations;
    int iNumAllowedCommemorations;
    // XP2 declaration 0x274c7a0
    bool operator==(const GameCore::GameEras::Reflection::PlayerChoices1 & rhs) const;
    // XP2 declaration 0x274c610
    bool operator!=(const GameCore::GameEras::Reflection::PlayerChoices1 & rhs) const;
};

} // namespace GameCore::GameEras::Reflection
