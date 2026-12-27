#pragma once

#include "Libraries.hpp"

#include "String/Basic.hpp"
#include "String/BasicT.hpp"

namespace GameCore::AI {

struct TriggeredTreeInfo {
    ::String::Basic TreeName;
    ::String::Basic OpName;
    int Priority;
    // XP2 declaration 0x21036b0
    TriggeredTreeInfo();
};

} // namespace GameCore::AI
