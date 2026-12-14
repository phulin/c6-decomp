#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Diplomacy/Action/Instance.hpp"

namespace xp2::GameCore::Diplomacy::Action {

class StatementResult : public GameCore::Diplomacy::Action::Instance {
public:
    // XP2 declaration 0x29110c0
    // XP2 declaration 0x29110f0
    virtual ~StatementResult();
private:
    GameCore::Diplomacy::Statement::ParameterMap m_kStatement;  // 0x28
};

} // namespace xp2::GameCore::Diplomacy::Action
