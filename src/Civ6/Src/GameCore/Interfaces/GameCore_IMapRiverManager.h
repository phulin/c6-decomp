#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Interfaces {

using NamedRiverTypesVector = eastl::vector<GameCore::NamedRiverTypes, eastl::allocator>;

} // namespace GameCore::Interfaces

namespace GameCore::Map::Reflection { struct RiverFlood1; }
namespace GameCore { struct PlotCoord; }
namespace Localization { class String; }

#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.h"

#include "CivTech/Libs/Types/Types_GUID.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Interfaces {

class IMapRiverManager1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c8a810
    static ::Types::GUID GetInterfaceId();
    virtual uint GetNumRivers() const = 0;
    virtual GameCore::NamedRiverTypes GetRiverTypeAtIndex(uint) const = 0;
    virtual GameCore::Interfaces::NamedRiverTypesVector GetRiverTypes(int) const = 0;
    virtual Localization::String GetRiverNameString(int) const = 0;
    virtual Localization::String GetRiverName(GameCore::NamedRiverTypes) const = 0;
    virtual GameCore::PlotCoord GetFloodplainLocation(GameCore::NamedRiverTypes) const = 0;
    virtual int GetNumFloodableRivers() const = 0;
    virtual int GetNumFloods() const = 0;
    virtual GameCore::NamedRiverTypes GetRiverForFloodplain(int) const = 0;
    virtual bool CanBeFlooded(int) const = 0;
    virtual bool IsFlooded(int, GameCore::Map::Reflection::RiverFlood1 *) const = 0;
};

} // namespace GameCore::Interfaces
