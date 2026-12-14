#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::AI::Control {

class Callbacks {
public:
    // XP2 declaration 0x213c5d0
    Callbacks();
    // XP2 declaration 0x213d490
    virtual const String::Basic & GetName() const;
private:
    xp2::Type<"const String::Basic"> s_DefaultName;
};

} // namespace xp2::GameCore::AI::Control
