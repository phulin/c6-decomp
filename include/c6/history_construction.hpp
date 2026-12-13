#pragma once

#include "c6/history.hpp"

namespace c6::builder { struct Parameters; }

namespace c6::history {

struct ResourceMonopolyGained : Dispatcher {
    bool Initialize();
    void OnSignal(Id player, Id resource) const;

#if 0 // XP2 scaffold
// GameCore::Game::History::ResourceMonopolyGained
public:
    // XP2 declaration 0x29eeb70
    ResourceMonopolyGained();
    // XP2 declaration 0x29ed550
    virtual ~ResourceMonopolyGained();  // virtual slot 0
#endif // XP2 scaffold
};

struct NationalParkCreatedDispatcher : Dispatcher {
    bool Initialize();
    void OnSignal(Id player, PlotCoord) const;

#if 0 // XP2 scaffold
// GameCore::Game::History::NationalParkCreatedDispatcher
public:
    // XP2 declaration 0x29f27b0
    NationalParkCreatedDispatcher();
    // XP2 declaration 0x29ed830
    virtual ~NationalParkCreatedDispatcher();  // virtual slot 0
#endif // XP2 scaffold
};

struct ProjectCompletedMomentDispatcher : Dispatcher {
    std::array<Id, 6> projects{};
    bool Initialize();
    void OnProjectCompleted(const found_city::Record*, Id project) const;

#if 0 // XP2 scaffold
// GameCore::Game::History::ProjectCompletedMomentDispatcher
public:
    // XP2 declaration 0x29f2a80
    ProjectCompletedMomentDispatcher();
    // XP2 declaration 0x29ed850
    virtual ~ProjectCompletedMomentDispatcher();  // virtual slot 0
#endif // XP2 scaffold
};

struct DistrictConstructedMomentDispatcher : Dispatcher {
    std::array<Id, 8> districts{};
    bool Initialize();
    void OnDistrictConstructed(const DistrictWork*, bool constructed) const;

#if 0 // XP2 scaffold
// GameCore::Game::History::DistrictConstructedMomentDispatcher
public:
    // XP2 declaration 0x29f1780
    DistrictConstructedMomentDispatcher();
    // XP2 declaration 0x29ed710
    virtual ~DistrictConstructedMomentDispatcher();  // virtual slot 0
#endif // XP2 scaffold
};

struct ImprovementConstructedMomentDispatcher : Dispatcher {
    std::array<Id, 8> improvements{};
    bool Initialize();
    void OnImprovementConstructed(const Map::Plot*, const builder::Parameters&) const;

#if 0 // XP2 scaffold
// GameCore::Game::History::ImprovementConstructedMomentDispatcher
public:
    // XP2 declaration 0x29f23e0
    ImprovementConstructedMomentDispatcher();
    // XP2 declaration 0x29ed7f0
    virtual ~ImprovementConstructedMomentDispatcher();  // virtual slot 0
#endif // XP2 scaffold
};

} // namespace c6::history
