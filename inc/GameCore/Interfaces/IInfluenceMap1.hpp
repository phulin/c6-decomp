#pragma once

#include "Libraries.hpp"

namespace GameCore { struct PlotCoord; }

#include "GameCore/Interfaces/ICvUnknown.hpp"
#include "Types/GUID.hpp"
#include "uint.hpp"

namespace GameCore::Interfaces {

class IInfluenceMap1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c898a0
    static ::Types::GUID GetInterfaceId();
    virtual int NumCells() const = 0;
    virtual void FillCells(short *, uint) const = 0;
    virtual int Find(GameCore::PlotCoord) const = 0;
    virtual int Find(int) const = 0;
};

} // namespace GameCore::Interfaces
