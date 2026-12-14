#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Unit/Operations/BaseHandler.hpp"

namespace xp2::GameCore::Unit::Operations {

class FoundCity : public GameCore::Unit::Operations::BaseHandler {
public:
    // XP2 declaration 0x2d9e140
    static GameCore::UnitOperationTypes GetOperationType();
    // XP2 declaration 0x2d9e6f0
    static bool MakeRequest(const GameCore::Player::UnitID kWho, GameCore::Unit::Operations::Request * pkRequest);
    // XP2 declaration 0x2d9e7c0
    virtual ~FoundCity();
};

} // namespace xp2::GameCore::Unit::Operations
