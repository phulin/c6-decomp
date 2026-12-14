#pragma once

#include "c6/history/history.hpp"

namespace c6::history {

struct CoastalFloodMitigated : Dispatcher {
    bool Initialize();
    void OnSignal(WorkerCityID, Id lowland) const;

};

struct RiverFloodMitigated : Dispatcher {
    bool Initialize();
    void OnSignal(Id player, Id river, Id event) const;

};

struct RandomEventSeaLevelDispatcher : Dispatcher {
    bool Initialize();
    void OnSignal(Id event) const;

};

struct CityPowerGeneratedFromResource : Dispatcher {
    bool Initialize();
    void OnSignal(const found_city::Record*, Id resource) const;

};

struct TradingPostChangedDispatcher : Dispatcher {
    bool Initialize();
    void OnSignal(const found_city::Record&, Id player, bool constructed) const;

};

struct RouteChangedDispatched : Dispatcher {
    Id railroad = -1;
    bool Initialize();
    void OnSignal(PlotCoord location, Id route, Id player) const;

};

} // namespace c6::history
