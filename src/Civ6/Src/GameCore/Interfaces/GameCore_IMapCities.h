#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Player { class ComponentID; }

#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.h"
#include "CivTech/Libs/Types/Types_GUID.h"

namespace GameCore::Interfaces {

class IMapCities1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c8aa90
    static ::Types::GUID GetInterfaceId();
    virtual const GameCore::Player::ComponentID GetCity(int, int) const = 0;
    virtual const GameCore::Player::ComponentID GetDistrict(int, int) const = 0;
};

} // namespace GameCore::Interfaces
