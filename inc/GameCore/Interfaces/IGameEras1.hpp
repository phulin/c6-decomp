#pragma once

#include "Libraries.hpp"

#include "GameCore/Interfaces/ICvUnknown.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "Types/GUID.hpp"

namespace GameCore::Interfaces {

class IGameEras1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c86ac0
    static ::Types::GUID GetInterfaceId();
    virtual int GetPlayerCurrentScore(GameCore::PlayerTypes) const = 0;
    virtual bool HasGoldenAge(GameCore::PlayerTypes) const = 0;
    virtual bool HasDarkAge(GameCore::PlayerTypes) const = 0;
};

} // namespace GameCore::Interfaces
