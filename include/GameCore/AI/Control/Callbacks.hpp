#pragma once

#include <string>

#include "xp2/types.hpp"

namespace GameCore::AI::Control {

class Callbacks {
public:
    Callbacks();
    virtual const std::string& GetName() const;
private:
    inline static const std::string s_DefaultName{};
};

} // namespace GameCore::AI::Control
