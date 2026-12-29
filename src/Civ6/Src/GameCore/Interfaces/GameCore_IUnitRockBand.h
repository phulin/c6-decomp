#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::UnitRockBand::Reflection { struct Variants1; }

#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.h"
#include "CivTech/Libs/Types/Types_GUID.h"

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

#include "Civ6/Src/GameCore/Interfaces/GameCore_UnitRockBand_Reflection.h"
namespace GameCore::Interfaces {
inline ::Types::GUID IUnitRockBand1::GetInterfaceId() {
    static const ::Types::GUID id = {0x5ff62397, 0x7803, 0x4640,
            {0xa0, 0x42, 0x6a, 0x20, 0x47, 0x80, 0xb8, 0xb1}};
    return id;
}
}
