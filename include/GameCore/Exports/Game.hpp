#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Game/Reflection/Constants1.hpp"
#include "GameCore/Game/Reflection/Variants1.hpp"
#include "GameCore/Interfaces/IGame1.hpp"

namespace GameCore::Exports {

class Game : public GameCore::Interfaces::IGame1 {
public:
    // XP2 declaration 0x2c85cc0
    static void operator delete(void * p);
    // XP2 declaration 0x2c85cd0
    static void* operator new(size_t bytes);
    // XP2 declaration 0x2c85ce0
    Game(GameCore::Game::Instance * pkGame);
    // XP2 declaration 0x2c85d40
    Game(const GameCore::Cache::Game::Instance * pkGame);
    // XP2 declaration 0x2c85d80
    ~Game();
    // XP2 declaration 0x2c85dc0
    virtual void * QueryInterface(::Types::GUID guidInterface);
    // XP2 declaration 0x2c85fe0
    virtual void Initialize();
    // XP2 declaration 0x2c85ff0
    virtual void Uninitialize();
    // XP2 declaration 0x2c86000
    virtual GameCore::Interfaces::ICvUnknown * EditComponent(::Types::GUID guidInterface);
    // XP2 declaration 0x2c86010
    virtual const GameCore::Interfaces::ICvUnknown * GetComponent(::Types::GUID guidInterface) const;
    // XP2 declaration 0x2c862e0
    virtual void Update();
    // XP2 declaration 0x2c862f0
    virtual void InitializeCache(bool bInitailizeChildObjects);
    // XP2 declaration 0x2c86320
    virtual void UninitializeCache();
    // XP2 declaration 0x2c86330
    virtual void UpdateCache(bool bUpdateChildObjects, bool bSyncCheck);
protected:
    // XP2 declaration 0x2c86370
    virtual void Destroy();
public:
    // XP2 declaration 0x2c86380
    virtual GameCore::PlayerTypes GetLocalPlayer() const;
    // XP2 declaration 0x2c863a0
    virtual bool ObserverCanSeePlayer(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2c863c0
    virtual const GameCore::Interfaces::ITradeManager1 * GetTradeManager() const;
    // XP2 declaration 0x2c86410
    virtual const GameCore::Interfaces::IGameGreatPeople1 * GetGreatPeople() const;
    // XP2 declaration 0x2c86460
    virtual const GameCore::Interfaces::IGameNationalParks1 * GetNationalParks() const;
    // XP2 declaration 0x2c864b0
    virtual const GameCore::Interfaces::IQuestsManager1 * GetQuestsManager() const;
    // XP2 declaration 0x2c86500
    virtual const GameCore::Interfaces::IGameReligion1 * GetReligion() const;
    // XP2 declaration 0x2c86550
    virtual GameCore::Interfaces::IMap1 * GetMap();
    // XP2 declaration 0x2c865a0
    virtual const GameCore::Interfaces::IMap1 * GetMap() const;
    // XP2 declaration 0x2c86620
    virtual GameCore::Interfaces::IPlayer1 * GetPlayer(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2c86690
    virtual const GameCore::Interfaces::IPlayer1 * GetPlayer(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2c86740
    virtual GameCore::Interfaces::IGameSummary1 * GetGameSummary();
    // XP2 declaration 0x2c86790
    virtual const GameCore::Interfaces::IGameSummary1 * GetGameSummary() const;
    // XP2 declaration 0x2c867e0
    virtual bool IsAiProcessing() const;
    // XP2 declaration 0x2c86800
    virtual bool IsTurnProcessing() const;
    // XP2 declaration 0x2c86820
    virtual bool IsHumanFirstActivated() const;
    // XP2 declaration 0x2c86840
    virtual GameCore::PlayerTypes GetPlayerProcessingAutomation() const;
    // XP2 declaration 0x2c86850
    virtual int GetCurrentPhase() const;
    // XP2 declaration 0x2c86870
    virtual bool IsAllowStrategicCommands(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2c86890
    virtual bool IsAllowTacticalCommands(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2c868b0
    virtual int GetCurrentTurn() const;
    // XP2 declaration 0x2c868d0
    virtual int GetMaxTurns() const;
    // XP2 declaration 0x2c868f0
    virtual void SetMaxTurns(int iMaxTurns);
    // XP2 declaration 0x2c86920
    virtual int GetEndTurn() const;
    // XP2 declaration 0x2c86940
    // DWARF: virtual const Data::TypedVariantMap & GetDynamicProperties() const;
    virtual const ::Data::TypedVariantMap & GetDynamicProperties() const;
    // XP2 declaration 0x2c86960
    // DWARF: virtual Data::TypedVariantMap & EditDynamicProperties();
    virtual ::Data::TypedVariantMap & EditDynamicProperties();
    // XP2 declaration 0x2c869f0
    virtual bool NeedsTurnAdvance() const;
    // XP2 declaration 0x2c86a00
    virtual uint32_t GetPhaseTimeLimitForPlayer(GameCore::PlayerTypes playerID, bool scaleOffTurn) const;
    // XP2 declaration 0x2c86a20
    // DWARF: virtual void FillCache(GameCore::Game::Reflection::Constants1 * pkData) const;
    virtual void FillCache(GameCore::Game::Reflection::Constants1 * pkData) const;
    // XP2 declaration 0x2c86a40
    // DWARF: virtual void FillCache(GameCore::Game::Reflection::Variants1 * pkData, bool bOnlyChanged) const;
    virtual void FillCache(GameCore::Game::Reflection::Variants1 * pkData, bool bOnlyChanged) const;
    // XP2 declaration 0x2c86a60
    virtual bool NeedsUpdate() const;
protected:
    // XP2 declaration 0x2c86ab0
    unsigned int IncrementReference();
    // XP2 declaration 0x2c86b80
    unsigned int DecrementReference();
private:
    GameCore::Game::Instance * m_pkGame;  // 0x8
    const GameCore::Cache::Game::Instance * m_pkCacheGame;  // 0x10
    unsigned int m_uiRefCount;  // 0x18
};

} // namespace GameCore::Exports
