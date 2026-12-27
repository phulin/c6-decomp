#pragma once

#include "Libraries.hpp"

namespace GameCore::GameNationalParks::Reflection { struct ParkData1; }
namespace GameCore { class NationalParkID; }
namespace GameCore { struct PlotCoord; }

#include "GameCore/Interfaces/ICvUnknown.hpp"
#include "Types/GUID.hpp"
#include "uint.hpp"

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
