#pragma once

#include "c6/history.hpp"

namespace c6::history {

// Borrow the same grants roster as the city lookup. Each subscription captures
// its own dispatcher, including the spy definition resolved at registration.
struct UnitDispatchers : Dispatcher {
    using Unit = initialization::StartingUnit;
    Id spy = -1;

    bool InitializeUnitCreated();
    void OnUnitCreated(const Unit*, const found_city::Record*) const;
    bool InitializeUnitPromoted();
    void OnUnitPromoted(const Unit*, Id level) const;
    bool InitializeArmyFormed();
    void OnArmyFormed(const Unit*) const;
    bool InitializeCorpsFormed();
    void OnCorpsFormed(const Unit*) const;
    bool InitializeHeroCreated();
    void OnHeroCreated(Unit*, Id hero) const;
    bool InitializeHeroExpired();
    void OnHeroExpired(Unit*, Id hero) const;
    bool InitializeConcert();
    void OnConcert(const Unit*, const PlotCoord&, Id tourism, Id result) const;

#if 0 // XP2 scaffold
// GameCore::Game::History::HeroCreated
public:
    // XP2 declaration 0x29ee420
    UnitDispatchers();
    // XP2 declaration 0x29ed4d0
    virtual ~UnitDispatchers();  // virtual slot 0
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::History::HeroExpired
public:
    // XP2 declaration 0x29ee900
    UnitDispatchers();
    // XP2 declaration 0x29ed530
    virtual ~UnitDispatchers();  // virtual slot 0
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::History::UnitArmyFormedMomentDispatcher
public:
    // XP2 declaration 0x29f3dc0
    UnitDispatchers();
    // XP2 declaration 0x29ed950
    virtual ~UnitDispatchers();  // virtual slot 0
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::History::UnitCorpsFormedMomentDispatcher
public:
    // XP2 declaration 0x29f4030
    UnitDispatchers();
    // XP2 declaration 0x29ed970
    virtual ~UnitDispatchers();  // virtual slot 0
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::History::UnitCreatedMomentDispatcher
public:
    // XP2 declaration 0x29f42a0
    UnitDispatchers();
    // XP2 declaration 0x29ed990
    virtual ~UnitDispatchers();  // virtual slot 0
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::History::UnitPromotedMomentDispatcher
public:
    // XP2 declaration 0x29f3c70
    UnitDispatchers();
    // XP2 declaration 0x29ed930
    virtual ~UnitDispatchers();  // virtual slot 0
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::History::UnitTourismBombMomentDispatcher
public:
    // XP2 declaration 0x29f47e0
    UnitDispatchers();
    // XP2 declaration 0x29ed9b0
    virtual ~UnitDispatchers();  // virtual slot 0
#endif // XP2 scaffold
};

} // namespace c6::history
