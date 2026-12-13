#pragma once

#if 0 // XP2 scaffold
// GameCore::Interfaces::IPlayerStats1
namespace GameCore::Interfaces {
class IPlayerStats1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c90580
    IPlayerStats1();
    // XP2 declaration 0x2c8d1e0
    static Types::GUID GetInterfaceId();
    // No separate body
    virtual int GetTotalCitiesLostToDisloyalty() const = 0;  // virtual slot 2
    // No separate body
    virtual int GetTotalCitiesGainedFromDisloyalty() const = 0;  // virtual slot 3
    // No separate body
    virtual int GetTotalNumberOfAlliancesFormed() const = 0;  // virtual slot 4
    // No separate body
    virtual int GetTotalNumberOfEmergencyAlliancesFormed() const = 0;  // virtual slot 5
    // No separate body
    virtual int GetTotalGovernorsAppointed() const = 0;  // virtual slot 6
    // No separate body
    virtual int GetTotalGovernorAssignments() const = 0;  // virtual slot 7
    // No separate body
    virtual int GetFertilityAddedByDroughts() const = 0;  // virtual slot 8
    // No separate body
    virtual int GetTilesDamagedByDroughts() const = 0;  // virtual slot 9
    // No separate body
    virtual int GetPopulationLostByDroughts() const = 0;  // virtual slot 10
    // No separate body
    virtual int GetUnitsKilledByDroughts() const = 0;  // virtual slot 11
    // No separate body
    virtual int GetFertilityAddedByFloods() const = 0;  // virtual slot 12
    // No separate body
    virtual int GetTilesDamagedByFloods() const = 0;  // virtual slot 13
    // No separate body
    virtual int GetPopulationLostByFloods() const = 0;  // virtual slot 14
    // No separate body
    virtual int GetUnitsKilledByFloods() const = 0;  // virtual slot 15
    // No separate body
    virtual int GetFertilityAddedByStorms() const = 0;  // virtual slot 16
    // No separate body
    virtual int GetTilesDamagedByStorms() const = 0;  // virtual slot 17
    // No separate body
    virtual int GetPopulationLostByStorms() const = 0;  // virtual slot 18
    // No separate body
    virtual int GetUnitsKilledByStorms() const = 0;  // virtual slot 19
    // No separate body
    virtual int GetFertilityAddedByVolcanos() const = 0;  // virtual slot 20
    // No separate body
    virtual int GetTilesDamagedByVolcanos() const = 0;  // virtual slot 21
    // No separate body
    virtual int GetPopulationLostByVolcanos() const = 0;  // virtual slot 22
    // No separate body
    virtual int GetUnitsKilledByVolcanos() const = 0;  // virtual slot 23
};
}
#endif // XP2 scaffold
