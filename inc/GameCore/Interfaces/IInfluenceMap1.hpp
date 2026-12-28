#pragma once

#include "Types/guid_t.hpp"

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

namespace GameCore::Interfaces {

// Linux XP2 RVA 0x2c898a0
inline ::Types::GUID IInfluenceMap1::GetInterfaceId() {
    static const ::Types::GUID id = {0xea9da81a, 0x9dd1, 0x44c9, {0x83, 0xaf, 0x92, 0xc7, 0x1e, 0x13, 0xf0, 0xc7}};
    return id;
}

} // namespace GameCore::Interfaces
