#pragma once

#include "c6/history/history.hpp"

namespace c6::builder { struct Parameters; }

namespace c6::history {

struct ResourceMonopolyGained : Dispatcher {
    bool Initialize();
    void OnSignal(Id player, Id resource) const;

};

struct NationalParkCreatedDispatcher : Dispatcher {
    bool Initialize();
    void OnSignal(Id player, PlotCoord) const;

};

struct ProjectCompletedMomentDispatcher : Dispatcher {
    std::array<Id, 6> projects{};
    bool Initialize();
    void OnProjectCompleted(const found_city::Record*, Id project) const;

};

struct DistrictConstructedMomentDispatcher : Dispatcher {
    std::array<Id, 8> districts{};
    bool Initialize();
    void OnDistrictConstructed(const DistrictWork*, bool constructed) const;

};

struct ImprovementConstructedMomentDispatcher : Dispatcher {
    std::array<Id, 8> improvements{};
    bool Initialize();
    void OnImprovementConstructed(const Map::Plot*, const builder::Parameters&) const;

};

} // namespace c6::history
