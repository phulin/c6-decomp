#pragma once

#include "XP2/Types.hpp"

#include <EASTL/vector.h>

namespace GameCore::GameEras::Reflection {

// Linux XP2 RVA 0x274c4a0 (implicit default constructor)
// Linux XP2 RVA 0x274c510 (implicit copy assignment)
// Linux XP2 RVA 0x274c550 (implicit destructor)
class PlayerChoices1 {
public:
    bool operator!=(const PlayerChoices1& rhs) const;
    bool operator==(const PlayerChoices1& rhs) const;
    eastl::vector<GameCore::CommemorationTypes> vCommemorateOptions;  // 0x0
    eastl::vector<int> vComplimentOptions;  // 0x20
    eastl::vector<GameCore::CommemorationTypes> vActiveCommemorations;  // 0x40
    int iNumAllowedCommemorations;  // 0x60
};

} // namespace GameCore::GameEras::Reflection
