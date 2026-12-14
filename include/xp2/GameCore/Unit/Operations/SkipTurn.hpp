#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Unit/Operations/BaseHandler.hpp"

namespace xp2::GameCore::Unit::Operations {

class SkipTurn : public GameCore::Unit::Operations::BaseHandler {
public:
    // XP2 declaration 0x2daca60
    virtual ~SkipTurn();
};

} // namespace xp2::GameCore::Unit::Operations
