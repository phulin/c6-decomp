#pragma once

#if 0 // XP2 scaffold
// GameCore::Interfaces::IGameAsynch1
namespace GameCore::Interfaces {
class IGameAsynch1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c86e70
    IGameAsynch1();
    // XP2 declaration 0x2c86e90
    static Types::GUID GetInterfaceId();
    // No separate body
    virtual bool IsAiProcessing() const = 0;  // virtual slot 2
    // No separate body
    virtual bool IsTurnProcessing() const = 0;  // virtual slot 3
    // No separate body
    virtual bool NeedsTurnAdvance() const = 0;  // virtual slot 4
    // No separate body
    virtual bool IsHumanFirstActivated() const = 0;  // virtual slot 5
    // No separate body
    virtual GameCore::PlayerTypes GetFirstTurnActiveHuman() const = 0;  // virtual slot 6
    // No separate body
    virtual GameCore::PlayerTypes GetPlayerProcessingAutomation() const = 0;  // virtual slot 7
    // No separate body
    virtual int GetCurrentPhase() const = 0;  // virtual slot 8
    // No separate body
    virtual bool IsAllowStrategicCommands(GameCore::PlayerTypes) const = 0;  // virtual slot 9
    // No separate body
    virtual bool IsAllowTacticalCommands(GameCore::PlayerTypes) const = 0;  // virtual slot 10
    // No separate body
    virtual int GetCurrentTurn() const = 0;  // virtual slot 11
    // No separate body
    virtual uint32 GetPhaseTimeLimitForPlayer(GameCore::PlayerTypes, bool) const = 0;  // virtual slot 12
    // No separate body
    virtual uint32 CountSeqHumanTurnsUntilPlayerTurn(GameCore::PlayerTypes, bool) const = 0;  // virtual slot 13
    // No separate body
    virtual uint32 GetBasePhaseTimeLimit() const = 0;  // virtual slot 14
    // No separate body
    virtual GameCore::PlayerTypes GetLocalPlayer() const = 0;  // virtual slot 15
};
}
#endif // XP2 scaffold
