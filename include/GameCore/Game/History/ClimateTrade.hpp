#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Game/History/Manager.hpp"

namespace c6::history {

struct CoastalFloodMitigated : Dispatcher {
    bool Initialize();
    void OnSignal(WorkerCityID, Id lowland) const;

public:
    // XP2 declaration 0x29ed690
    void Destruct();
    // XP2 declaration 0x29f0c90
    static void Construct();
};

struct RiverFloodMitigated : Dispatcher {
    bool Initialize();
    void OnSignal(Id player, Id river, Id event) const;

public:
    // XP2 declaration 0x29ed8b0
    void Destruct();
    // XP2 declaration 0x29f31c0
    static void Construct();
};

struct RandomEventSeaLevelDispatcher : Dispatcher {
    bool Initialize();
    void OnSignal(Id event) const;

public:
    // XP2 declaration 0x29ed870
    void Destruct();
    // XP2 declaration 0x29f2bf0
    static void Construct();
};

struct CityPowerGeneratedFromResource : Dispatcher {
    bool Initialize();
    void OnSignal(const found_city::Record*, Id resource) const;

public:
    // XP2 declaration 0x29ed630
    void Destruct();
    // XP2 declaration 0x29f0450
    static void Construct();
};

struct TradingPostChangedDispatcher : Dispatcher {
    bool Initialize();
    void OnSignal(const found_city::Record&, Id player, bool constructed) const;

public:
    // XP2 declaration 0x29ed910
    void Destruct();
    // XP2 declaration 0x29f39f0
    static void Construct();
};

struct RouteChangedDispatched : Dispatcher {
    Id railroad = -1;
    bool Initialize();
    void OnSignal(PlotCoord location, Id route, Id player) const;

public:
    // XP2 declaration 0x29ed8d0
    void Destruct();
    // XP2 declaration 0x29f3520
    static void Construct();
};

} // namespace c6::history
