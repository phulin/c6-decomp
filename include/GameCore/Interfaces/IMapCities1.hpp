#pragma once

#include "xp2/types.hpp"
#include "GameCore/Interfaces/ICvUnknown.hpp"

namespace GameCore::Interfaces {

class IMapCities1 : public GameCore::Interfaces::ICvUnknown {
public:
    IMapCities1();
    static ::Types::GUID GetInterfaceId();

    virtual const GameCore::Player::ComponentID GetCity(int iX, int iY) const = 0;
    virtual const GameCore::Player::ComponentID GetDistrict(int iX, int iY) const = 0;
};

} // namespace GameCore::Interfaces
