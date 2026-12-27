#pragma once

#include "Libraries.hpp"

namespace GameCore::Player { class ComponentID; }

#include "GameCore/Interfaces/ICvUnknown.hpp"
#include "Types/GUID.hpp"

namespace GameCore::Interfaces {

class IMapCities1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c8aa90
    static ::Types::GUID GetInterfaceId();
    virtual const GameCore::Player::ComponentID GetCity(int, int) const = 0;
    virtual const GameCore::Player::ComponentID GetDistrict(int, int) const = 0;
};

} // namespace GameCore::Interfaces
