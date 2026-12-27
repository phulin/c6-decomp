#pragma once

#include "Libraries.hpp"

#include "GameCore/Interfaces/ICvUnknown.hpp"
#include "Types/GUID.hpp"

namespace GameCore::Interfaces {

class IPlayerStats1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c8d1e0
    static ::Types::GUID GetInterfaceId();
    virtual int GetTotalCitiesLostToDisloyalty() const = 0;
    virtual int GetTotalCitiesGainedFromDisloyalty() const = 0;
    virtual int GetTotalNumberOfAlliancesFormed() const = 0;
    virtual int GetTotalNumberOfEmergencyAlliancesFormed() const = 0;
    virtual int GetTotalGovernorsAppointed() const = 0;
    virtual int GetTotalGovernorAssignments() const = 0;
    virtual int GetFertilityAddedByDroughts() const = 0;
    virtual int GetTilesDamagedByDroughts() const = 0;
    virtual int GetPopulationLostByDroughts() const = 0;
    virtual int GetUnitsKilledByDroughts() const = 0;
    virtual int GetFertilityAddedByFloods() const = 0;
    virtual int GetTilesDamagedByFloods() const = 0;
    virtual int GetPopulationLostByFloods() const = 0;
    virtual int GetUnitsKilledByFloods() const = 0;
    virtual int GetFertilityAddedByStorms() const = 0;
    virtual int GetTilesDamagedByStorms() const = 0;
    virtual int GetPopulationLostByStorms() const = 0;
    virtual int GetUnitsKilledByStorms() const = 0;
    virtual int GetFertilityAddedByVolcanos() const = 0;
    virtual int GetTilesDamagedByVolcanos() const = 0;
    virtual int GetPopulationLostByVolcanos() const = 0;
    virtual int GetUnitsKilledByVolcanos() const = 0;
};

} // namespace GameCore::Interfaces
