#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Player/Operations/BaseHandler.hpp"

namespace xp2::GameCore::Player::Operations {

class StartObserverMode : public GameCore::Player::Operations::BaseHandler {
public:
    // XP2 declaration 0x2b5a570
    virtual bool Write(Serialization::OStream & saveTo) const;
    // XP2 declaration 0x2b5a580
    virtual bool Read(Serialization::IStream & loadFrom);
    // XP2 declaration 0x2b5a590
    static GameCore::Player::Operations::BaseHandler * Create();
    // XP2 declaration 0x2b5a600
    virtual ~StartObserverMode();
};

} // namespace xp2::GameCore::Player::Operations
