#pragma once

#include "xp2/types.hpp"
#include "GameCore/Interfaces/ICvUnknown.hpp"

namespace GameCore::Interfaces {

class IPlayerCities1 : public GameCore::Interfaces::ICvUnknown {
public:
    IPlayerCities1();
    static ::Types::GUID GetInterfaceId();

    virtual int GetNetAmenities() const = 0;
    virtual GameCore::Interfaces::ICity1 * Find(GameCore::IDType id) const = 0;
    virtual unsigned int GetSize() const = 0;
    virtual xp2::Type<"GameCore::Interfaces::IPlayerCities1::CityListConstIterator"> Begin() const = 0;
    virtual xp2::Type<"GameCore::Interfaces::IPlayerCities1::CityListConstIterator"> Next(xp2::Type<"GameCore::Interfaces::IPlayerCities1::CityListConstIterator"> kIter) const = 0;
    virtual xp2::Type<"GameCore::Interfaces::IPlayerCities1::CityListConstIterator"> End() const = 0;
    virtual GameCore::Interfaces::ICity1 * Get(xp2::Type<"GameCore::Interfaces::IPlayerCities1::CityListConstIterator"> kIter) const = 0;
};

} // namespace GameCore::Interfaces
