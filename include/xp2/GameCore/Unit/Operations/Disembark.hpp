#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Unit/Operations/MoveTo.hpp"

namespace xp2::GameCore::Unit::Operations {

class Disembark : public GameCore::Unit::Operations::MoveTo {
public:
    // XP2 declaration 0x2d9cb40
    virtual ~Disembark();
};

} // namespace xp2::GameCore::Unit::Operations
