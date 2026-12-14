#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Unit/Operations/BaseHandler.hpp"

namespace xp2::GameCore::Unit::Operations {

class Upgrade : public GameCore::Unit::Operations::BaseHandler {
public:
    // XP2 declaration 0x2db9360
    static GameCore::Unit::Operations::Request MakeRequest();
    // XP2 declaration 0x2db9390
    virtual ~Upgrade();
};

} // namespace xp2::GameCore::Unit::Operations
