#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::CityCitizens::Reflection { struct Constants1; }
namespace GameCore::CityCitizens::Reflection { struct Variants1; }
namespace GameCore { struct PlotCoord; }

#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.h"
#include "CivTech/Libs/Types/Types_GUID.h"

namespace GameCore::Interfaces {

class ICityCitizens1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c7b200
    static ::Types::GUID GetInterfaceId();
    virtual bool IsPlotWorked(const GameCore::PlotCoord &) const = 0;
    virtual void FillCache(GameCore::CityCitizens::Reflection::Constants1 *) = 0;
    virtual void FillCache(GameCore::CityCitizens::Reflection::Variants1 *, bool) = 0;
};

} // namespace GameCore::Interfaces
