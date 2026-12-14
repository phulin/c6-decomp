#pragma once

#include "Localization/String.hpp"

#include "xp2/types.hpp"
#include "GameCore/Interfaces/ICvUnknown.hpp"

namespace GameCore::Interfaces {

class IMapRiverManager1 : public GameCore::Interfaces::ICvUnknown {
public:
    static ::Types::GUID GetInterfaceId();
    IMapRiverManager1();

    virtual unsigned int GetNumRivers() const = 0;
    virtual GameCore::NamedRiverTypes GetRiverTypeAtIndex(unsigned int uiIndex) const = 0;
    virtual GameCore::Interfaces::NamedRiverTypesVector GetRiverTypes(int iPlotIndex) const = 0;
    virtual Localization::String GetRiverNameString(int iPlotIndex) const = 0;
    virtual Localization::String GetRiverName(GameCore::NamedRiverTypes eRiver) const = 0;
    virtual GameCore::PlotCoord GetFloodplainLocation(GameCore::NamedRiverTypes eRiver) const = 0;
    virtual int GetNumFloodableRivers() const = 0;
    virtual int GetNumFloods() const = 0;
    virtual GameCore::NamedRiverTypes GetRiverForFloodplain(int iPlotIndex) const = 0;
    virtual bool CanBeFlooded(int iPlotIndex) const = 0;
    virtual bool IsFlooded(int iPlotIndex, GameCore::Map::Reflection::RiverFlood1 * pkFloodInfo) const = 0;
};

} // namespace GameCore::Interfaces
