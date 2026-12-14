#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Diplomacy/Action/Instance.hpp"

namespace xp2::GameCore::Diplomacy::Action {

class SetDelegation : public GameCore::Diplomacy::Action::Instance {
protected:
    // XP2 declaration 0x290eb00
    SetDelegation(GameCore::Diplomacy::Action::Types::Type eType);
public:
    // XP2 declaration 0x290eea0
    static GameCore::Diplomacy::Action::Instance * Create(GameCore::Diplomacy::Action::Types::Type eStatementTypeID);
    // XP2 declaration 0x290efd0
    virtual ~SetDelegation();
private:
    bool m_bState;  // 0x28
};

} // namespace xp2::GameCore::Diplomacy::Action
