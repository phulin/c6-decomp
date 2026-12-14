#pragma once

#include "c6/history/history.hpp"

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

};

} // namespace c6::history
