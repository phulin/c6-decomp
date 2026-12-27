#pragma once

#include "Libraries.hpp"

namespace GameCore::Interfaces { class IDistrict1; }

#include "GameCore/IDType.hpp"
#include "GameCore/Interfaces/ICvUnknown.hpp"
#include "Types/GUID.hpp"
#include "uint.hpp"

namespace GameCore::Interfaces {

class IPlayerDistricts1 : public GameCore::Interfaces::ICvUnknown {
public:
    using DistrictListConstIterator = void *;
    // XP2 declaration 0x2c8f540
    static ::Types::GUID GetInterfaceId();
    virtual GameCore::Interfaces::IDistrict1 * Find(GameCore::IDType) const = 0;
    virtual uint GetSize() const = 0;
    virtual GameCore::Interfaces::IPlayerDistricts1::DistrictListConstIterator Begin() const = 0;
    virtual GameCore::Interfaces::IPlayerDistricts1::DistrictListConstIterator Next(GameCore::Interfaces::IPlayerDistricts1::DistrictListConstIterator) const = 0;
    virtual GameCore::Interfaces::IPlayerDistricts1::DistrictListConstIterator End() const = 0;
    virtual GameCore::Interfaces::IDistrict1 * Get(GameCore::Interfaces::IPlayerDistricts1::DistrictListConstIterator) const = 0;
};

} // namespace GameCore::Interfaces
