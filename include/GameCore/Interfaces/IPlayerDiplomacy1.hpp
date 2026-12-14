#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Interfaces/ICvUnknown.hpp"

namespace GameCore::Interfaces {

class IPlayerDiplomacy1 : public GameCore::Interfaces::ICvUnknown {
public:
    IPlayerDiplomacy1();
    static ::Types::GUID GetInterfaceId();

    virtual bool IsAtWarWith(GameCore::PlayerTypes ePlayer) const = 0;
    virtual bool IsEnforcingBorders(GameCore::PlayerTypes ePlayer) const = 0;
    virtual void FillCache(GameCore::PlayerDiplomacy::Reflection::Variants1 * pkBuffer) = 0;
};

} // namespace GameCore::Interfaces
