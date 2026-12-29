#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Interfaces { class ICity1; }

#include "Civ6/Src/GameCore/Interfaces/GameCore_IDType.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.h"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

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

#include "Civ6/Src/GameCore/Interfaces/GameCore_ICity.h"
namespace GameCore::Interfaces {
inline ::Types::GUID IPlayerCities1::GetInterfaceId() {
    static const ::Types::GUID id = {0xeb356ec3, 0xeac0, 0x4a29,
            {0x83, 0xf5, 0xcf, 0xad, 0x0f, 0x4f, 0xfa, 0xf0}};
    return id;
}
}
