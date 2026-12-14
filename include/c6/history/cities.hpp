#pragma once

#include "c6/history/history.hpp"

namespace c6::history {

struct CityPopulationChangedMomentDispatcher : Dispatcher {
    bool Initialize();
    void OnSignal(const found_city::Record*, Id delta) const;

};

struct CityTransferredMomentDispatcher : Dispatcher {
    bool Initialize();
    void OnSignal(const found_city::Record*, Id recipient, Hash transfer) const;

};

struct DisloyalCityKeptMomentDispatcher : Dispatcher {
    bool Initialize();
    void OnSignal(Id player, const found_city::Record*) const;

};

struct CityBuiltMomentDispatcher : Dispatcher {
    bool Initialize();
    void VisitWonder(const Map::Plot*, Id& feature) const;
    void VisitCity(const Map::Plot*, Id owner, NotificationTarget& nearby) const;
    void VisitRiver(const Map::Plot*, Id& river) const;
    void VisitVolcano(const Map::Plot*, Id& volcano) const;
    void OnSignal(const found_city::Record*, bool transfer) const;

};

} // namespace c6::history
