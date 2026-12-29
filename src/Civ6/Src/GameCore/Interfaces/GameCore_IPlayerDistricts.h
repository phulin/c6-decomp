#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Interfaces { class IDistrict1; }

#include "Civ6/Src/GameCore/Interfaces/GameCore_IDType.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.h"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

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

#include "Civ6/Src/GameCore/Interfaces/GameCore_IDistrict.h"
namespace GameCore::Interfaces {
inline ::Types::GUID IPlayerDistricts1::GetInterfaceId() {
    static const ::Types::GUID id = {0xb62c440b, 0xc44d, 0x4bba,
            {0xa7, 0x22, 0x7c, 0xdf, 0x58, 0xcd, 0x84, 0x59}};
    return id;
}
}
