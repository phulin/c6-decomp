#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Diplomacy/Action/Instance.hpp"

namespace xp2::GameCore::Diplomacy::Action {

class SetWarState : public GameCore::Diplomacy::Action::Instance {
protected:
    // XP2 declaration 0x29105a0
    SetWarState(GameCore::Diplomacy::Action::Types::Type eType);
public:
    // XP2 declaration 0x2910c00
    virtual ~SetWarState();
private:
    GameCore::WarTypes m_eWarType;  // 0x28
    bool m_bIsJointWar;  // 0x2c
};

} // namespace xp2::GameCore::Diplomacy::Action
