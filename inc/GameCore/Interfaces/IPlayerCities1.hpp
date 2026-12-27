#pragma once

#include "Libraries.hpp"

namespace GameCore::Interfaces { class ICity1; }

#include "GameCore/IDType.hpp"
#include "GameCore/Interfaces/ICvUnknown.hpp"
#include "Types/GUID.hpp"
#include "uint.hpp"

namespace GameCore::Interfaces {

class IPlayerCities1 : public GameCore::Interfaces::ICvUnknown {
public:
    using CityListConstIterator = void *;
    // XP2 declaration 0x2c8d730
    static ::Types::GUID GetInterfaceId();
    virtual int GetNetAmenities() const = 0;
    virtual GameCore::Interfaces::ICity1 * Find(GameCore::IDType) const = 0;
    virtual uint GetSize() const = 0;
    virtual GameCore::Interfaces::IPlayerCities1::CityListConstIterator Begin() const = 0;
    virtual GameCore::Interfaces::IPlayerCities1::CityListConstIterator Next(GameCore::Interfaces::IPlayerCities1::CityListConstIterator) const = 0;
    virtual GameCore::Interfaces::IPlayerCities1::CityListConstIterator End() const = 0;
    virtual GameCore::Interfaces::ICity1 * Get(GameCore::Interfaces::IPlayerCities1::CityListConstIterator) const = 0;
};

} // namespace GameCore::Interfaces
