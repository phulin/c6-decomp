#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Interfaces/ICvUnknown.hpp"

namespace GameCore::Interfaces {

class IPlayerDistricts1 : public GameCore::Interfaces::ICvUnknown {
public:
    using DistrictListConstIterator = void*;

    IPlayerDistricts1();
    static ::Types::GUID GetInterfaceId();

    virtual GameCore::Interfaces::IDistrict1 * Find(GameCore::IDType id) const = 0;
    virtual unsigned int GetSize() const = 0;
    virtual DistrictListConstIterator Begin() const = 0;
    virtual DistrictListConstIterator Next(DistrictListConstIterator kIter) const = 0;
    virtual DistrictListConstIterator End() const = 0;
    virtual GameCore::Interfaces::IDistrict1 * Get(DistrictListConstIterator kIter) const = 0;
};

} // namespace GameCore::Interfaces
