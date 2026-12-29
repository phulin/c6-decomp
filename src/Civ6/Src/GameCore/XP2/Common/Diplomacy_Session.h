#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Diplomacy { class Manager; }
namespace GameCore::Diplomacy::Statement { class Instance; }

#include "Civ6/Src/GameCore/Interfaces/GameCore_Diplomacy_Types.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Diplomacy::Session {

class Instance {
    friend class GameCore::Diplomacy::Manager;
    GameCore::PlayerTypes m_eFromPlayer;
    GameCore::PlayerTypes m_eToPlayer;
    GameCore::Diplomacy::SessionID m_id;
    GameCore::Diplomacy::Statement::List m_kHistoricalStatements;
    GameCore::Diplomacy::Statement::List m_kPendingStatements;
    GameCore::Diplomacy::Statement::List m_kQueuedStatements;
public:
    // XP2 declaration 0x2916d10
    Instance();
    // XP2 declaration 0x2916d70
    ~Instance();
    // XP2 declaration 0x2722f70
    GameCore::Diplomacy::SessionID GetID() const;
    // XP2 declaration 0x27814b0
    GameCore::PlayerTypes GetFromPlayer() const;
    // XP2 declaration 0x2915120
    void SetFromPlayer(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x27814c0
    GameCore::PlayerTypes GetToPlayer() const;
    // XP2 declaration 0x2915130
    void SetToPlayer(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2917360
    void Validate();
    // XP2 declaration 0x2916f00
    uint GetStatementCount(GameCore::PlayerTypes ePlayer, GameCore::Diplomacy::DiplomacyDirection eDirection) const;
    const GameCore::Diplomacy::Statement::Instance * GetStatement(uint, GameCore::Diplomacy::DiplomacyDirection) const;
    // XP2 declaration 0x2917860
    const GameCore::Diplomacy::Statement::Instance * GetResponseStatement(GameCore::PlayerTypes eForPlayer) const;
    // XP2 declaration 0x2917030
    bool HasPendingStatement(GameCore::PlayerTypes ePlayer, GameCore::Diplomacy::DiplomacyDirection eDirection) const;
    // XP2 declaration 0x2917140
    uint GetPendingStatementCount(GameCore::PlayerTypes ePlayer, GameCore::Diplomacy::DiplomacyDirection eDirection) const;
    // XP2 declaration 0x2917270
    GameCore::Diplomacy::Statement::Instance * RemoveNextPendingStatement(GameCore::PlayerTypes ePlayer, GameCore::PlayerTypes eOtherPlayer, GameCore::Diplomacy::DiplomacyDirection eDirection);
    // XP2 declaration 0x2917470
    bool HasQueuedStatements() const;
    // XP2 declaration 0x2917490
    bool HasQueuedStatement(GameCore::PlayerTypes ePlayer, GameCore::Diplomacy::DiplomacyDirection eDirection) const;
    // XP2 declaration 0x29175a0
    uint GetQueuedStatementCount(GameCore::PlayerTypes ePlayer, GameCore::Diplomacy::DiplomacyDirection eDirection) const;
    // XP2 declaration 0x29176d0
    bool Add(GameCore::Diplomacy::Statement::Instance * pkStatement);
    // XP2 declaration 0x29177b0
    bool AddStatement(GameCore::PlayerTypes eFromPlayer, GameCore::Diplomacy::Statement::Types::Type eType, const GameCore::Diplomacy::Statement::ParameterMap * pkValue);
    // XP2 declaration 0x2917800
    bool AddResponse(GameCore::PlayerTypes eFromPlayer, uint uiResponseKey, const GameCore::Diplomacy::Statement::ParameterMap * pkValue);
    // XP2 declaration 0x2917910
    bool AddCommand(GameCore::Diplomacy::Session::CommandTypes::Type eCommand, GameCore::PlayerTypes eFromPlayer, const GameCore::Diplomacy::Statement::ParameterMap * pkValue);
    // XP2 declaration 0x2917b30
    void Close(GameCore::PlayerTypes eFromPlayer);
protected:
    // XP2 declaration 0x2917970
    void Process(GameCore::Diplomacy::Statement::Instance * pkStatement);
    // XP2 declaration 0x2917ab0
    void Process(GameCore::Diplomacy::Session::CommandTypes::Type eCommand, GameCore::PlayerTypes eFromPlayer, const GameCore::Diplomacy::Statement::ParameterMap & kValues);
    // XP2 declaration 0x2917b10
    void AddToQueue(GameCore::Diplomacy::Statement::Instance * pkStatement);
    // XP2 declaration 0x2917ac0
    bool ProcessQueue();
    // XP2 declaration 0x2915110
    void SetID(GameCore::Diplomacy::SessionID id);
    // XP2 declaration 0x29179c0
    void RemoveMatchingPendingStatement(GameCore::Diplomacy::Statement::Instance * pkStatement);
};

} // namespace GameCore::Diplomacy::Session

#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
namespace GameCore::Diplomacy::Session {
inline SessionID Instance::GetID() const { return m_id; }
}
namespace GameCore::Diplomacy::Session {
inline PlayerTypes Instance::GetFromPlayer() const { return m_eFromPlayer; }
}
namespace GameCore::Diplomacy::Session {
inline void Instance::SetFromPlayer(PlayerTypes ePlayer) { m_eFromPlayer = ePlayer; }
}
namespace GameCore::Diplomacy::Session {
inline PlayerTypes Instance::GetToPlayer() const { return m_eToPlayer; }
}
namespace GameCore::Diplomacy::Session {
inline void Instance::SetToPlayer(PlayerTypes ePlayer) { m_eToPlayer = ePlayer; }
}
namespace GameCore::Diplomacy::Session {
inline void Instance::SetID(SessionID id) { m_id = id; }
}

namespace GameCore::Diplomacy::Session {

// XP2 declaration 0x2917b60
GameCore::PlayerTypes GetPlayer1FromID(GameCore::Diplomacy::SessionID id);
// XP2 declaration 0x2917b70
GameCore::PlayerTypes GetPlayer2FromID(GameCore::Diplomacy::SessionID id);
// XP2 declaration 0x2917b40
GameCore::Diplomacy::SessionID MakeID(GameCore::PlayerTypes ePlayer1, GameCore::PlayerTypes ePlayer2);

} // namespace GameCore::Diplomacy::Session
