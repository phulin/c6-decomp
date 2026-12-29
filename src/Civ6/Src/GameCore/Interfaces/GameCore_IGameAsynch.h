#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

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

namespace GameCore::Interfaces {
inline ::Types::GUID IGameAsynch1::GetInterfaceId() {
    static const ::Types::GUID id = {0xc20575a9, 0xda08, 0x4ec3,
            {0xaf, 0xb2, 0xf1, 0x6a, 0xe2, 0xbc, 0x34, 0xbd}};
    return id;
}
}
