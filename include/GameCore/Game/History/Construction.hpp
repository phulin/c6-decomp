#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Game/History/Manager.hpp"

namespace c6::builder { struct Parameters; }

namespace c6::history {

struct ResourceMonopolyGained : Dispatcher {
    bool Initialize();
    void OnSignal(Id player, Id resource) const;

public:
    // XP2 declaration 0x29ed550
    void Destruct();
    // XP2 declaration 0x29eeb70
    static void Construct();
};

struct NationalParkCreatedDispatcher : Dispatcher {
    bool Initialize();
    void OnSignal(Id player, PlotCoord) const;

public:
    // XP2 declaration 0x29ed830
    void Destruct();
    // XP2 declaration 0x29f27b0
    static void Construct();
};

struct ProjectCompletedMomentDispatcher : Dispatcher {
    std::array<Id, 6> projects{};
    bool Initialize();
    void OnProjectCompleted(const found_city::Record*, Id project) const;

public:
    // XP2 declaration 0x29ed850
    void Destruct();
    // XP2 declaration 0x29f2a80
    static void Construct();
};

struct DistrictConstructedMomentDispatcher : Dispatcher {
    std::array<Id, 8> districts{};
    bool Initialize();
    void OnDistrictConstructed(const DistrictWork*, bool constructed) const;

public:
    // XP2 declaration 0x29ed710
    void Destruct();
    // XP2 declaration 0x29f1780
    static void Construct();
};

struct ImprovementConstructedMomentDispatcher : Dispatcher {
    std::array<Id, 8> improvements{};
    bool Initialize();
    void OnImprovementConstructed(const Map::Plot*, const builder::Parameters&) const;

public:
    // XP2 declaration 0x29ed7f0
    void Destruct();
    // XP2 declaration 0x29f23e0
    static void Construct();
};

} // namespace c6::history
