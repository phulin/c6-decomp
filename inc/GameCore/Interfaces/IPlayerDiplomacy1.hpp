#pragma once

#include "Libraries.hpp"

namespace GameCore::PlayerDiplomacy::Reflection { struct Variants1; }

#include "GameCore/Interfaces/ICvUnknown.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "Types/GUID.hpp"

namespace GameCore::Interfaces {

class IPlayerDiplomacy1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c8f170
    static ::Types::GUID GetInterfaceId();
    virtual bool IsAtWarWith(GameCore::PlayerTypes) const = 0;
    virtual bool IsEnforcingBorders(GameCore::PlayerTypes) const = 0;
    virtual void FillCache(GameCore::PlayerDiplomacy::Reflection::Variants1 *) = 0;
};

} // namespace GameCore::Interfaces
