#pragma once

#include "Libraries.hpp"

namespace GameCore::UnitRockBand::Reflection { struct Variants1; }

#include "GameCore/Interfaces/ICvUnknown.hpp"
#include "Types/GUID.hpp"

namespace GameCore::Interfaces {

class IUnitRockBand1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c94510
    static ::Types::GUID GetInterfaceId();
    virtual int GetRockBandLevel() const = 0;
    virtual int GetAlbumSales() const = 0;
    virtual bool IsMaxLevel() const = 0;
    virtual bool IsMaxPromotions() const = 0;
    virtual void FillCache(GameCore::UnitRockBand::Reflection::Variants1 *) = 0;
};

} // namespace GameCore::Interfaces
