#pragma once

#include "Libraries.hpp"

namespace GameCore::Map::Reflection { struct RiverFlood1; }
namespace GameCore { struct PlotCoord; }
namespace Localization { class String; }

#include "GameCore/Interfaces/ICvUnknown.hpp"
#include "GameCore/Interfaces/NamedRiverTypesVector.hpp"
#include "GameCore/NamedRiverTypes.hpp"
#include "Types/GUID.hpp"
#include "uint.hpp"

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
