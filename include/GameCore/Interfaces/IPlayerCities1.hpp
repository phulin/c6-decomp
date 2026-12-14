#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Interfaces/ICvUnknown.hpp"

namespace GameCore::Interfaces {

class IPlayerCities1 : public GameCore::Interfaces::ICvUnknown {
public:
    using CityListConstIterator = void*;

    IPlayerCities1();
    static ::Types::GUID GetInterfaceId();

    virtual int GetNetAmenities() const = 0;
    virtual GameCore::Interfaces::ICity1 * Find(GameCore::IDType id) const = 0;
    virtual unsigned int GetSize() const = 0;
    virtual CityListConstIterator Begin() const = 0;
    virtual CityListConstIterator Next(CityListConstIterator kIter) const = 0;
    virtual CityListConstIterator End() const = 0;
    virtual GameCore::Interfaces::ICity1 * Get(CityListConstIterator kIter) const = 0;
};

} // namespace GameCore::Interfaces
