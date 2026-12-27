#pragma once

#include "Libraries.hpp"

#include "GameCore/Interfaces/ICvUnknown.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "Types/GUID.hpp"
#include "uint32.hpp"

namespace GameCore::Interfaces {

class IGameAsynch1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c86e90
    static ::Types::GUID GetInterfaceId();
    virtual bool IsAiProcessing() const = 0;
    virtual bool IsTurnProcessing() const = 0;
    virtual bool NeedsTurnAdvance() const = 0;
    virtual bool IsHumanFirstActivated() const = 0;
    virtual GameCore::PlayerTypes GetFirstTurnActiveHuman() const = 0;
    virtual GameCore::PlayerTypes GetPlayerProcessingAutomation() const = 0;
    virtual int GetCurrentPhase() const = 0;
    virtual bool IsAllowStrategicCommands(GameCore::PlayerTypes) const = 0;
    virtual bool IsAllowTacticalCommands(GameCore::PlayerTypes) const = 0;
    virtual int GetCurrentTurn() const = 0;
    virtual uint32 GetPhaseTimeLimitForPlayer(GameCore::PlayerTypes, bool) const = 0;
    virtual uint32 CountSeqHumanTurnsUntilPlayerTurn(GameCore::PlayerTypes, bool) const = 0;
    virtual uint32 GetBasePhaseTimeLimit() const = 0;
    virtual GameCore::PlayerTypes GetLocalPlayer() const = 0;
};

} // namespace GameCore::Interfaces
