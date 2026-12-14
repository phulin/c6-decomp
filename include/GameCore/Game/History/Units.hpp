#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Game/History/Manager.hpp"

namespace GameCore::Game::History {

// Borrow the same grants roster as the city lookup. Each subscription captures
// its own dispatcher, including the spy definition resolved at registration.
struct UnitCorpsFormedMomentDispatcher : IHistoricMomentDispatcher {
    using Unit = GameCore::Unit::Instance;
    Simulation::History::Id spy = -1;

    bool InitializeUnitCreated();
    void OnUnitCreated(const Unit*, const GameCore::City::Instance*) const;
    bool InitializeUnitPromoted();
    void OnUnitPromoted(const Unit*, Simulation::History::Id level) const;
    bool InitializeArmyFormed();
    void OnArmyFormed(const Unit*) const;
    bool InitializeCorpsFormed();
    void OnCorpsFormed(const Unit*) const;
    bool InitializeHeroCreated();
    void OnHeroCreated(Unit*, Simulation::History::Id hero) const;
    bool InitializeHeroExpired();
    void OnHeroExpired(Unit*, Simulation::History::Id hero) const;
    bool InitializeConcert();
    void OnConcert(const Unit*, const Simulation::PlotCoord&, Simulation::History::Id tourism, Simulation::History::Id result) const;

public:
    // XP2 declaration 0x29ed970
    void Destruct();
    // XP2 declaration 0x29f4030
    static void Construct();
};

} // namespace GameCore::Game::History
