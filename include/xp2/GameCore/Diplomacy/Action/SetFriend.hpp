#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Diplomacy/Action/Instance.hpp"

namespace xp2::GameCore::Diplomacy::Action {

class SetFriend : public GameCore::Diplomacy::Action::Instance {
protected:
    // XP2 declaration 0x290f800
    SetFriend(GameCore::Diplomacy::Action::Types::Type eType);
public:
    // XP2 declaration 0x290fb30
    static GameCore::Diplomacy::Action::Instance * Create(GameCore::Diplomacy::Action::Types::Type eStatementTypeID);
    // XP2 declaration 0x290fc90
    virtual ~SetFriend();
private:
    bool m_bState;  // 0x28
    bool m_bStopAsking;  // 0x29
};

} // namespace xp2::GameCore::Diplomacy::Action
