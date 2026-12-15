#pragma once

#include "String/Basic.hpp"

#include "XP2/Types.hpp"

namespace GameCore::AI::Control {

class Callbacks {
public:
    Callbacks();
    virtual const String::Basic& GetName() const;
private:
    inline static const String::Basic s_DefaultName{};
};

} // namespace GameCore::AI::Control
