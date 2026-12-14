#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Diplomacy::Session {

class Instance {
public:
    // XP2 declaration 0x2916d70
    ~Instance();
private:
    GameCore::PlayerTypes m_eFromPlayer;  // 0x0
    GameCore::PlayerTypes m_eToPlayer;  // 0x4
    GameCore::Diplomacy::SessionID m_id;  // 0x8
    GameCore::Diplomacy::Statement::List m_kHistoricalStatements;  // 0x10
    GameCore::Diplomacy::Statement::List m_kPendingStatements;  // 0x28
    GameCore::Diplomacy::Statement::List m_kQueuedStatements;  // 0x40
};

} // namespace xp2::GameCore::Diplomacy::Session
