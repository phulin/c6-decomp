#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Game/History/Manager.hpp"

namespace c6::history {

struct CityPopulationChangedMomentDispatcher : Dispatcher {
    bool Initialize();
    void OnSignal(const found_city::Record*, Id delta) const;

public:
    // XP2 declaration 0x29ed610
    void Destruct();
    // XP2 declaration 0x29f01e0
    static void Construct();
};

struct CityTransferredMomentDispatcher : Dispatcher {
    bool Initialize();
    void OnSignal(const found_city::Record*, Id recipient, Hash transfer) const;

public:
    // XP2 declaration 0x29ed650
    void Destruct();
    // XP2 declaration 0x29f07b0
    static void Construct();
};

struct DisloyalCityKeptMomentDispatcher : Dispatcher {
    bool Initialize();
    void OnSignal(Id player, const found_city::Record*) const;

public:
    // XP2 declaration 0x29ed6f0
    void Destruct();
    // XP2 declaration 0x29f1510
    static void Construct();
};

struct CityBuiltMomentDispatcher : Dispatcher {
    bool Initialize();
    void VisitWonder(const Map::Plot*, Id& feature) const;
    void VisitCity(const Map::Plot*, Id owner, NotificationTarget& nearby) const;
    void VisitRiver(const Map::Plot*, Id& river) const;
    void VisitVolcano(const Map::Plot*, Id& volcano) const;
    void OnSignal(const found_city::Record*, bool transfer) const;

public:
    // XP2 declaration 0x29ed5d0
    void Destruct();
    // XP2 declaration 0x29ef810
    static void Construct();
};

} // namespace c6::history
