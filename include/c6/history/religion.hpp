#pragma once

#include "c6/history/history.hpp"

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

};

} // namespace c6::history
