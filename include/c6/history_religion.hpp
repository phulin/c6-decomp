#pragma once

#include "c6/history.hpp"

namespace c6::governors { struct Instance; }
namespace c6::religion { struct CityReligion; }

namespace c6::history {

struct ReligionDispatchers : Dispatcher {
    bool InitializeBeliefAdded();
    void OnBeliefAdded(Id player, Id religion, Id belief) const;
    bool InitializeInquisitionLaunched();
    void OnInquisitionLaunched(Id player, Id religion) const;
    bool InitializeReligionFounded();
    void OnReligionFounded(Id player, Id religion) const;
    bool InitializeCityChangesReligion();
    void OnCityChangesReligion(const religion::CityReligion*, Id previous, Id current) const;
    bool InitializeGovernorAppointed();
    void OnGovernorAppointed(const governors::Instance*) const;
    bool InitializeGovernorPromoted();
    void OnGovernorPromoted(const governors::Instance*, Id promotion) const;

#if 0 // XP2 scaffold
// GameCore::Game::History::BeliefAddedToReligionMomentDispatcher
public:
    // XP2 declaration 0x29ef420
    ReligionDispatchers();
    // XP2 declaration 0x29ed590
    virtual ~ReligionDispatchers();  // virtual slot 0
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::History::CityChangesReligionMomentDispatcher
public:
    // XP2 declaration 0x29efc90
    ReligionDispatchers();
    // XP2 declaration 0x29ed5f0
    virtual ~ReligionDispatchers();  // virtual slot 0
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::History::GovernorAppointedMomentDispatcher
public:
    // XP2 declaration 0x29f2170
    ReligionDispatchers();
    // XP2 declaration 0x29ed7d0
    virtual ~ReligionDispatchers();  // virtual slot 0
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::History::GovernorPromotedMomentDispatcher
public:
    // XP2 declaration 0x29f1f00
    ReligionDispatchers();
    // XP2 declaration 0x29ed7b0
    virtual ~ReligionDispatchers();  // virtual slot 0
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::History::InquisitionLaunchedMomentDispatcher
public:
    // XP2 declaration 0x29f2540
    ReligionDispatchers();
    // XP2 declaration 0x29ed810
    virtual ~ReligionDispatchers();  // virtual slot 0
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::History::ReligionFoundedMomentDispatcher
public:
    // XP2 declaration 0x29f2f50
    ReligionDispatchers();
    // XP2 declaration 0x29ed890
    virtual ~ReligionDispatchers();  // virtual slot 0
#endif // XP2 scaffold
};

} // namespace c6::history
