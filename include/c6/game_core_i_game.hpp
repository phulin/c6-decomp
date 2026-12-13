#pragma once

#if 0 // XP2 scaffold
// GameCore::Interfaces::IGame1
namespace GameCore::Interfaces {
class IGame1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c86a70
    IGame1();
    // XP2 declaration 0x2c86a90
    static Types::GUID GetInterfaceId();
    // No separate body
    virtual void Initialize() = 0;  // virtual slot 2
    // No separate body
    virtual void Uninitialize() = 0;  // virtual slot 3
    // No separate body
    virtual GameCore::Interfaces::ICvUnknown * EditComponent(Types::GUID) = 0;  // virtual slot 4
    // No separate body
    virtual const GameCore::Interfaces::ICvUnknown * GetComponent(Types::GUID) const = 0;  // virtual slot 5
    // No separate body
    virtual void Update() = 0;  // virtual slot 6
    // No separate body
    virtual void InitializeCache(bool) = 0;  // virtual slot 7
    // No separate body
    virtual void UninitializeCache() = 0;  // virtual slot 8
    // No separate body
    virtual void UpdateCache(bool, bool) = 0;  // virtual slot 9
    // No separate body
    virtual bool NeedsUpdate() const = 0;  // virtual slot 10
    // No separate body
    virtual const GameCore::Interfaces::ITradeManager1 * GetTradeManager() const = 0;  // virtual slot 11
    // No separate body
    virtual const GameCore::Interfaces::IGameGreatPeople1 * GetGreatPeople() const = 0;  // virtual slot 12
    // No separate body
    virtual const GameCore::Interfaces::IGameNationalParks1 * GetNationalParks() const = 0;  // virtual slot 13
    // No separate body
    virtual const GameCore::Interfaces::IQuestsManager1 * GetQuestsManager() const = 0;  // virtual slot 14
    // No separate body
    virtual const GameCore::Interfaces::IGameReligion1 * GetReligion() const = 0;  // virtual slot 15
    // No separate body
    virtual GameCore::Interfaces::IMap1 * GetMap() = 0;  // virtual slot 16
    // No separate body
    virtual const GameCore::Interfaces::IMap1 * GetMap() const = 0;  // virtual slot 17
    // No separate body
    virtual GameCore::Interfaces::IPlayer1 * GetPlayer(GameCore::PlayerTypes) = 0;  // virtual slot 18
    // No separate body
    virtual const GameCore::Interfaces::IPlayer1 * GetPlayer(GameCore::PlayerTypes) const = 0;  // virtual slot 19
    // No separate body
    virtual GameCore::Interfaces::IGameSummary1 * GetGameSummary() = 0;  // virtual slot 20
    // No separate body
    virtual const GameCore::Interfaces::IGameSummary1 * GetGameSummary() const = 0;  // virtual slot 21
    // No separate body
    virtual bool IsAiProcessing() const = 0;  // virtual slot 22
    // No separate body
    virtual bool IsTurnProcessing() const = 0;  // virtual slot 23
    // No separate body
    virtual bool IsHumanFirstActivated() const = 0;  // virtual slot 24
    // No separate body
    virtual GameCore::PlayerTypes GetPlayerProcessingAutomation() const = 0;  // virtual slot 25
    // No separate body
    virtual int GetCurrentPhase() const = 0;  // virtual slot 26
    // No separate body
    virtual bool IsAllowStrategicCommands(GameCore::PlayerTypes) const = 0;  // virtual slot 27
    // No separate body
    virtual bool IsAllowTacticalCommands(GameCore::PlayerTypes) const = 0;  // virtual slot 28
    // No separate body
    virtual int GetCurrentTurn() const = 0;  // virtual slot 29
    // No separate body
    virtual bool NeedsTurnAdvance() const = 0;  // virtual slot 30
    // No separate body
    virtual int GetMaxTurns() const = 0;  // virtual slot 31
    // No separate body
    virtual void SetMaxTurns(int) = 0;  // virtual slot 32
    // No separate body
    virtual int GetEndTurn() const = 0;  // virtual slot 33
    // No separate body
    virtual const Data::TypedVariantMap & GetDynamicProperties() const = 0;  // virtual slot 34
    // No separate body
    virtual Data::TypedVariantMap & EditDynamicProperties() = 0;  // virtual slot 35
    // No separate body
    virtual uint32 GetPhaseTimeLimitForPlayer(GameCore::PlayerTypes, bool) const = 0;  // virtual slot 36
    // No separate body
    virtual GameCore::PlayerTypes GetLocalPlayer() const = 0;  // virtual slot 37
    // No separate body
    virtual bool ObserverCanSeePlayer(GameCore::PlayerTypes) const = 0;  // virtual slot 38
    // No separate body
    virtual void FillCache(GameCore::Game::Reflection::Constants1 *) const = 0;  // virtual slot 39
    // No separate body
    virtual void FillCache(GameCore::Game::Reflection::Variants1 *, bool) const = 0;  // virtual slot 40
};
}
#endif // XP2 scaffold
