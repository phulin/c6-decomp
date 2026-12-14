#pragma once

#include "xp2/types.hpp"
#include "GameCore/Interfaces/ICvUnknown.hpp"

namespace GameCore::Interfaces {

class IPlayerDistricts1 : public GameCore::Interfaces::ICvUnknown {
public:
    IPlayerDistricts1();
    static ::Types::GUID GetInterfaceId();

    virtual GameCore::Interfaces::IDistrict1 * Find(GameCore::IDType id) const = 0;
    virtual unsigned int GetSize() const = 0;
    virtual xp2::Type<"GameCore::Interfaces::IPlayerDistricts1::DistrictListConstIterator"> Begin() const = 0;
    virtual xp2::Type<"GameCore::Interfaces::IPlayerDistricts1::DistrictListConstIterator"> Next(xp2::Type<"GameCore::Interfaces::IPlayerDistricts1::DistrictListConstIterator"> kIter) const = 0;
    virtual xp2::Type<"GameCore::Interfaces::IPlayerDistricts1::DistrictListConstIterator"> End() const = 0;
    virtual GameCore::Interfaces::IDistrict1 * Get(xp2::Type<"GameCore::Interfaces::IPlayerDistricts1::DistrictListConstIterator"> kIter) const = 0;
};

} // namespace GameCore::Interfaces
