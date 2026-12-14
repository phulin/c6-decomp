#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Diplomacy/Action/Instance.hpp"

namespace xp2::GameCore::Diplomacy::Action {

class SetPromise : public GameCore::Diplomacy::Action::Instance {
public:
    // XP2 declaration 0x2910580
    virtual ~SetPromise();
private:
    GameCore::PromiseTypes m_ePromiseType;  // 0x28
    int m_iTurnPromiseMade;  // 0x2c
    bool m_bPromiseTurnedDown;  // 0x30
};

} // namespace xp2::GameCore::Diplomacy::Action
