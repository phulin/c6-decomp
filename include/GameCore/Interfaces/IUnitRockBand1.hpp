#pragma once

#include "xp2/types.hpp"
#include "GameCore/Interfaces/ICvUnknown.hpp"

namespace GameCore::Interfaces {

class IUnitRockBand1 : public GameCore::Interfaces::ICvUnknown {
public:
    IUnitRockBand1();
    static ::Types::GUID GetInterfaceId();

    virtual int GetRockBandLevel() const = 0;
    virtual int GetAlbumSales() const = 0;
    virtual bool IsMaxLevel() const = 0;
    virtual bool IsMaxPromotions() const = 0;
    virtual void FillCache(GameCore::UnitRockBand::Reflection::Variants1 * pkBuffer) = 0;
};

} // namespace GameCore::Interfaces
