#pragma once

#if 0 // XP2 scaffold
// GameCore::Exports::GameAsynch
namespace GameCore::Exports {
class GameAsynch : public GameCore::Interfaces::IGameAsynch1 {
public:
    // XP2 declaration 0x2c86bd0
    GameAsynch(GameCore::Game::Instance * pkGame);
    // XP2 declaration 0x2c86c10
    GameAsynch(const GameCore::Cache::Game::Instance * pkGame);
    // XP2 declaration 0x2c86c50
    ~GameAsynch();
    // XP2 declaration 0x2c86c60
    virtual void * QueryInterface(Types::GUID guidInterface);  // virtual slot 0
    // XP2 declaration 0x2c86cf0
    virtual bool IsAiProcessing() const;  // virtual slot 2
    // XP2 declaration 0x2c86d10
    virtual bool IsTurnProcessing() const;  // virtual slot 3
    // XP2 declaration 0x2c86d30
    virtual bool NeedsTurnAdvance() const;  // virtual slot 4
    // XP2 declaration 0x2c86d40
    virtual bool IsHumanFirstActivated() const;  // virtual slot 5
    // XP2 declaration 0x2c86dc0
    virtual GameCore::PlayerTypes GetFirstTurnActiveHuman() const;  // virtual slot 6
    // XP2 declaration 0x2c86de0
    virtual GameCore::PlayerTypes GetPlayerProcessingAutomation() const;  // virtual slot 7
    // XP2 declaration 0x2c86d60
    virtual int GetCurrentPhase() const;  // virtual slot 8
    // XP2 declaration 0x2c86d80
    virtual bool IsAllowStrategicCommands(GameCore::PlayerTypes ePlayer) const;  // virtual slot 9
    // XP2 declaration 0x2c86da0
    virtual bool IsAllowTacticalCommands(GameCore::PlayerTypes ePlayer) const;  // virtual slot 10
    // XP2 declaration 0x2c86df0
    virtual int GetCurrentTurn() const;  // virtual slot 11
    // XP2 declaration 0x2c86e10
    virtual uint32 GetPhaseTimeLimitForPlayer(GameCore::PlayerTypes playerID, bool scaleOffTurn) const;  // virtual slot 12
    // XP2 declaration 0x2c86e30
    virtual uint32 CountSeqHumanTurnsUntilPlayerTurn(GameCore::PlayerTypes playerID, bool onlyCountFinishedPlayers) const;  // virtual slot 13
    // XP2 declaration 0x2c86e50
    virtual uint32 GetBasePhaseTimeLimit() const;  // virtual slot 14
    // XP2 declaration 0x2c86cd0
    virtual GameCore::PlayerTypes GetLocalPlayer() const;  // virtual slot 15
protected:
    GameCore::Game::Instance * m_pkGame;  // offset 0x8
    const GameCore::Cache::Game::Instance * m_pkCacheGame;  // offset 0x10
    // XP2 declaration 0x2c86cc0
    virtual void Destroy();  // virtual slot 1
private:
    uint m_uiRefCount;  // offset 0x18
protected:
    // XP2 declaration 0x2c86eb0
    unsigned int IncrementReference();
    // XP2 declaration 0x2c86ec0
    unsigned int DecrementReference();
    // No separate body
    unsigned int GetReferenceCount() const;
public:
    // XP2 declaration 0x2c86bb0
    static void operator delete(void * p);
    // XP2 declaration 0x2c86bc0
    static void * operator new(size_t bytes);
};
}
#endif // XP2 scaffold
