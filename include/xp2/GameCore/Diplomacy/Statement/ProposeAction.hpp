#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Diplomacy/Statement/Instance.hpp"

namespace xp2::GameCore::Diplomacy::Statement {

class ProposeAction : public GameCore::Diplomacy::Statement::Instance {
public:
    // XP2 declaration 0x291b980
    // XP2 declaration 0x291b9c0
    virtual ~ProposeAction();
private:
    GameCore::Diplomacy::Action::Instance * m_pkProposedAction;  // 0x38
    GameCore::Diplomacy::Action::Instance * m_pkCounterAction;  // 0x40
    bool m_bAllowCounterAction;  // 0x48
};

} // namespace xp2::GameCore::Diplomacy::Statement
