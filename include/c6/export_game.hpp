#pragma once

#if 0 // XP2 scaffold
// GameCore::Exports::Game
namespace GameCore::Exports {
class Game : public GameCore::Interfaces::IGame1 {
public:
    // XP2 declaration 0x2c85ce0
    Game(GameCore::Game::Instance * pkGame);
    // XP2 declaration 0x2c85d40
    Game(const GameCore::Cache::Game::Instance * pkGame);
    // XP2 declaration 0x2c85d80
    ~Game();
    // XP2 declaration 0x2c85dc0
    virtual void * QueryInterface(Types::GUID guidInterface);  // virtual slot 0
    // XP2 declaration 0x2c85fe0
    virtual void Initialize();  // virtual slot 2
    // XP2 declaration 0x2c85ff0
    virtual void Uninitialize();  // virtual slot 3
    // XP2 declaration 0x2c86000
    virtual GameCore::Interfaces::ICvUnknown * EditComponent(Types::GUID guidInterface);  // virtual slot 4
    // XP2 declaration 0x2c86010
    virtual const GameCore::Interfaces::ICvUnknown * GetComponent(Types::GUID guidInterface) const;  // virtual slot 5
    // XP2 declaration 0x2c862e0
    virtual void Update();  // virtual slot 6
    // XP2 declaration 0x2c862f0
    virtual void InitializeCache(bool bInitailizeChildObjects);  // virtual slot 7
    // XP2 declaration 0x2c86320
    virtual void UninitializeCache();  // virtual slot 8
    // XP2 declaration 0x2c86330
    virtual void UpdateCache(bool bUpdateChildObjects, bool bSyncCheck);  // virtual slot 9
    // XP2 declaration 0x2c86a60
    virtual bool NeedsUpdate() const;  // virtual slot 10
    // XP2 declaration 0x2c863c0
    virtual const GameCore::Interfaces::ITradeManager1 * GetTradeManager() const;  // virtual slot 11
    // XP2 declaration 0x2c86410
    virtual const GameCore::Interfaces::IGameGreatPeople1 * GetGreatPeople() const;  // virtual slot 12
    // XP2 declaration 0x2c86460
    virtual const GameCore::Interfaces::IGameNationalParks1 * GetNationalParks() const;  // virtual slot 13
    // XP2 declaration 0x2c864b0
    virtual const GameCore::Interfaces::IQuestsManager1 * GetQuestsManager() const;  // virtual slot 14
    // XP2 declaration 0x2c86500
    virtual const GameCore::Interfaces::IGameReligion1 * GetReligion() const;  // virtual slot 15
    // XP2 declaration 0x2c86550
    virtual GameCore::Interfaces::IMap1 * GetMap();  // virtual slot 16
    // XP2 declaration 0x2c865a0
    virtual const GameCore::Interfaces::IMap1 * GetMap() const;  // virtual slot 17
    // XP2 declaration 0x2c86620
    virtual GameCore::Interfaces::IPlayer1 * GetPlayer(GameCore::PlayerTypes ePlayer);  // virtual slot 18
    // XP2 declaration 0x2c86690
    virtual const GameCore::Interfaces::IPlayer1 * GetPlayer(GameCore::PlayerTypes ePlayer) const;  // virtual slot 19
    // XP2 declaration 0x2c86740
    virtual GameCore::Interfaces::IGameSummary1 * GetGameSummary();  // virtual slot 20
    // XP2 declaration 0x2c86790
    virtual const GameCore::Interfaces::IGameSummary1 * GetGameSummary() const;  // virtual slot 21
    // XP2 declaration 0x2c867e0
    virtual bool IsAiProcessing() const;  // virtual slot 22
    // XP2 declaration 0x2c86800
    virtual bool IsTurnProcessing() const;  // virtual slot 23
    // XP2 declaration 0x2c86820
    virtual bool IsHumanFirstActivated() const;  // virtual slot 24
    // XP2 declaration 0x2c86840
    virtual GameCore::PlayerTypes GetPlayerProcessingAutomation() const;  // virtual slot 25
    // XP2 declaration 0x2c86850
    virtual int GetCurrentPhase() const;  // virtual slot 26
    // XP2 declaration 0x2c86870
    virtual bool IsAllowStrategicCommands(GameCore::PlayerTypes ePlayer) const;  // virtual slot 27
    // XP2 declaration 0x2c86890
    virtual bool IsAllowTacticalCommands(GameCore::PlayerTypes ePlayer) const;  // virtual slot 28
    // XP2 declaration 0x2c868b0
    virtual int GetCurrentTurn() const;  // virtual slot 29
    // XP2 declaration 0x2c869f0
    virtual bool NeedsTurnAdvance() const;  // virtual slot 30
    // XP2 declaration 0x2c868d0
    virtual int GetMaxTurns() const;  // virtual slot 31
    // XP2 declaration 0x2c868f0
    virtual void SetMaxTurns(int iMaxTurns);  // virtual slot 32
    // XP2 declaration 0x2c86920
    virtual int GetEndTurn() const;  // virtual slot 33
    // XP2 declaration 0x2c86940
    virtual const Data::TypedVariantMap & GetDynamicProperties() const;  // virtual slot 34
    // XP2 declaration 0x2c86960
    virtual Data::TypedVariantMap & EditDynamicProperties();  // virtual slot 35
    // XP2 declaration 0x2c86a00
    virtual uint32 GetPhaseTimeLimitForPlayer(GameCore::PlayerTypes playerID, bool scaleOffTurn) const;  // virtual slot 36
    // XP2 declaration 0x2c86380
    virtual GameCore::PlayerTypes GetLocalPlayer() const;  // virtual slot 37
    // XP2 declaration 0x2c863a0
    virtual bool ObserverCanSeePlayer(GameCore::PlayerTypes ePlayer) const;  // virtual slot 38
    // XP2 declaration 0x2c86a20
    virtual void FillCache(GameCore::Game::Reflection::Constants1 * pkData) const;  // virtual slot 39
    // XP2 declaration 0x2c86a40
    virtual void FillCache(GameCore::Game::Reflection::Variants1 * pkData, bool bOnlyChanged) const;  // virtual slot 40
protected:
    GameCore::Game::Instance * m_pkGame;  // offset 0x8
    const GameCore::Cache::Game::Instance * m_pkCacheGame;  // offset 0x10
    // XP2 declaration 0x2c86370
    virtual void Destroy();  // virtual slot 1
private:
    uint m_uiRefCount;  // offset 0x18
protected:
    // XP2 declaration 0x2c86ab0
    unsigned int IncrementReference();
    // XP2 declaration 0x2c86b80
    unsigned int DecrementReference();
    // No separate body
    unsigned int GetReferenceCount() const;
public:
    // XP2 declaration 0x2c85cc0
    static void operator delete(void * p);
    // XP2 declaration 0x2c85cd0
    static void * operator new(size_t bytes);
};
}
#endif // XP2 scaffold
