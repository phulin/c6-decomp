#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Interfaces/IGameAsynch1.hpp"

namespace GameCore::Exports {

class GameAsynch : public GameCore::Interfaces::IGameAsynch1 {
public:
    static void operator delete(void * p);
    static void* operator new(size_t bytes);
    GameAsynch(GameCore::Game::Instance * pkGame);
    GameAsynch(const GameCore::Cache::Game::Instance * pkGame);
    ~GameAsynch();
    void * QueryInterface(::Types::GUID guidInterface) override;
protected:
    void Destroy() override;
public:
    // XP2 declaration 0x2c86cd0
    GameCore::PlayerTypes GetLocalPlayer() const override;
    // XP2 declaration 0x2c86cf0
    bool IsAiProcessing() const override;
    // XP2 declaration 0x2c86d10
    bool IsTurnProcessing() const override;
    // XP2 declaration 0x2c86d30
    bool NeedsTurnAdvance() const override;
    // XP2 declaration 0x2c86d40
    bool IsHumanFirstActivated() const override;
    // XP2 declaration 0x2c86d60
    int GetCurrentPhase() const override;
    // XP2 declaration 0x2c86d80
    bool IsAllowStrategicCommands(GameCore::PlayerTypes ePlayer) const override;
    // XP2 declaration 0x2c86da0
    bool IsAllowTacticalCommands(GameCore::PlayerTypes ePlayer) const override;
    // XP2 declaration 0x2c86dc0
    GameCore::PlayerTypes GetFirstTurnActiveHuman() const override;
    // XP2 declaration 0x2c86de0
    GameCore::PlayerTypes GetPlayerProcessingAutomation() const override;
    // XP2 declaration 0x2c86df0
    int GetCurrentTurn() const override;
    // XP2 declaration 0x2c86e10
    uint32_t GetPhaseTimeLimitForPlayer(GameCore::PlayerTypes playerID, bool scaleOffTurn) const override;
    // XP2 declaration 0x2c86e30
    uint32_t CountSeqHumanTurnsUntilPlayerTurn(GameCore::PlayerTypes playerID, bool onlyCountFinishedPlayers) const override;
    // XP2 declaration 0x2c86e50
    uint32_t GetBasePhaseTimeLimit() const override;
protected:
    unsigned int IncrementReference();
    unsigned int DecrementReference();
private:
    GameCore::Game::Instance * m_pkGame;  // 0x8
    const GameCore::Cache::Game::Instance * m_pkCacheGame;  // 0x10
    unsigned int m_uiRefCount;  // 0x18
};

} // namespace GameCore::Exports
