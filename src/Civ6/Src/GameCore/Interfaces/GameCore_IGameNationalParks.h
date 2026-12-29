#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::GameNationalParks::Reflection { struct ParkData1; }
namespace GameCore { class NationalParkID; }
namespace GameCore { struct PlotCoord; }

#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.h"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Interfaces {

class IGameNationalParks1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c88a60
    static ::Types::GUID GetInterfaceId();
    virtual uint GetCount() const = 0;
    virtual void GetAtIndex(uint, GameCore::GameNationalParks::Reflection::ParkData1 *) const = 0;
    virtual bool GetAtLocation(const GameCore::PlotCoord &, GameCore::GameNationalParks::Reflection::ParkData1 *) const = 0;
    virtual bool FindParkID(GameCore::NationalParkID, GameCore::GameNationalParks::Reflection::ParkData1 *) const = 0;
    virtual bool HasParkAtLocation(const GameCore::PlotCoord &) const = 0;
};

} // namespace GameCore::Interfaces
