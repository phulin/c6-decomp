#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::PlayerInfluence::Reflection { struct Variants1; }

#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/Types/Types_GUID.h"

namespace GameCore::Interfaces {

class IPlayerInfluence1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c8fee0
    static ::Types::GUID GetInterfaceId();
    virtual bool CanGiveInfluence() const = 0;
    virtual GameCore::FixedPoint GetPointsEarned() const = 0;
    virtual GameCore::FixedPoint GetPointsPerTurn() const = 0;
    virtual int GetPointsThreshold() const = 0;
    virtual int GetTokensPerThreshold() const = 0;
    virtual int GetTokensToGive() const = 0;
    virtual bool CanReceiveInfluence() const = 0;
    virtual GameCore::PlayerTypes GetSuzerain() const = 0;
    virtual int GetTokensReceived(GameCore::PlayerTypes) const = 0;
    virtual int GetMostTokensReceived() const = 0;
    virtual void FillCache(GameCore::PlayerInfluence::Reflection::Variants1 *) = 0;
};

} // namespace GameCore::Interfaces
