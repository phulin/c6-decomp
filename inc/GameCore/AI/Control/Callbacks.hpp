#pragma once

#include "Libraries.hpp"

#include "String/Basic.hpp"

namespace GameCore::AI::Control {

class Callbacks {
    static const ::String::Basic s_DefaultName;
public:
    // XP2 declaration 0x213d490
    virtual const ::String::Basic & GetName() const;
};

} // namespace GameCore::AI::Control
