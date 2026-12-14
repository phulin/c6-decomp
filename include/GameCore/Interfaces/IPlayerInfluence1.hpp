#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Interfaces/ICvUnknown.hpp"

namespace GameCore::Interfaces {

class IPlayerInfluence1 : public GameCore::Interfaces::ICvUnknown {
public:
    IPlayerInfluence1();
    static ::Types::GUID GetInterfaceId();

    virtual bool CanGiveInfluence() const = 0;
    virtual GameCore::FixedPoint GetPointsEarned() const = 0;
    virtual GameCore::FixedPoint GetPointsPerTurn() const = 0;
    virtual int GetPointsThreshold() const = 0;
    virtual int GetTokensPerThreshold() const = 0;
    virtual int GetTokensToGive() const = 0;
    virtual bool CanReceiveInfluence() const = 0;
    virtual GameCore::PlayerTypes GetSuzerain() const = 0;
    virtual int GetTokensReceived(GameCore::PlayerTypes eFromPlayer) const = 0;
    virtual int GetMostTokensReceived() const = 0;
    virtual void FillCache(GameCore::PlayerInfluence::Reflection::Variants1 * pkBuffer) = 0;
};

} // namespace GameCore::Interfaces
