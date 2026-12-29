#pragma once

#include "CivTech/Libs/Types/Types_GUID.h"

#include "Reconstruction/inc/Libraries.hpp"

#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.h"
#include "CivTech/Libs/Types/Types_GUID.h"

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

namespace GameCore::Interfaces {

// Linux XP2 RVA 0x2c8d1e0
inline ::Types::GUID IPlayerStats1::GetInterfaceId() {
    static const ::Types::GUID id = {0xb7623efe, 0xd754, 0x4771, {0x87, 0x7d, 0x27, 0x6b, 0xd3, 0xf1, 0x2a, 0x51}};
    return id;
}

} // namespace GameCore::Interfaces
