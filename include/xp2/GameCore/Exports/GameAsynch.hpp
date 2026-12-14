#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Interfaces/IGameAsynch1.hpp"

namespace xp2::GameCore::Exports {

class GameAsynch : public GameCore::Interfaces::IGameAsynch1 {
public:
    // XP2 declaration 0x2c86bb0
    static void operator delete(void * p);
    // XP2 declaration 0x2c86bc0
    static void* operator new(size_t bytes);
    // XP2 declaration 0x2c86bd0
    GameAsynch(GameCore::Game::Instance * pkGame);
    // XP2 declaration 0x2c86c10
    GameAsynch(const GameCore::Cache::Game::Instance * pkGame);
    // XP2 declaration 0x2c86c50
    ~GameAsynch();
    // XP2 declaration 0x2c86c60
    virtual void * QueryInterface(Types::GUID guidInterface);
protected:
    // XP2 declaration 0x2c86cc0
    virtual void Destroy();
public:
    // XP2 declaration 0x2c86cd0
    virtual GameCore::PlayerTypes GetLocalPlayer() const;
    // XP2 declaration 0x2c86cf0
    virtual bool IsAiProcessing() const;
    // XP2 declaration 0x2c86d10
    virtual bool IsTurnProcessing() const;
    // XP2 declaration 0x2c86d30
    virtual bool NeedsTurnAdvance() const;
    // XP2 declaration 0x2c86d40
    virtual bool IsHumanFirstActivated() const;
    // XP2 declaration 0x2c86d60
    virtual int GetCurrentPhase() const;
    // XP2 declaration 0x2c86d80
    virtual bool IsAllowStrategicCommands(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2c86da0
    virtual bool IsAllowTacticalCommands(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2c86dc0
    virtual GameCore::PlayerTypes GetFirstTurnActiveHuman() const;
    // XP2 declaration 0x2c86de0
    virtual GameCore::PlayerTypes GetPlayerProcessingAutomation() const;
    // XP2 declaration 0x2c86df0
    virtual int GetCurrentTurn() const;
    // XP2 declaration 0x2c86e10
    virtual uint32_t GetPhaseTimeLimitForPlayer(GameCore::PlayerTypes playerID, bool scaleOffTurn) const;
    // XP2 declaration 0x2c86e30
    virtual uint32_t CountSeqHumanTurnsUntilPlayerTurn(GameCore::PlayerTypes playerID, bool onlyCountFinishedPlayers) const;
    // XP2 declaration 0x2c86e50
    virtual uint32_t GetBasePhaseTimeLimit() const;
protected:
    // XP2 declaration 0x2c86eb0
    unsigned int IncrementReference();
    // XP2 declaration 0x2c86ec0
    unsigned int DecrementReference();
private:
    GameCore::Game::Instance * m_pkGame;  // 0x8
    const GameCore::Cache::Game::Instance * m_pkCacheGame;  // 0x10
    unsigned int m_uiRefCount;  // 0x18
};

} // namespace xp2::GameCore::Exports
