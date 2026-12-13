#pragma once

#if 0 // XP2 scaffold
// GameCore::Exports::PlayerStats
namespace GameCore::Exports {
class PlayerStats : public GameCore::Interfaces::IPlayerStats1 {
public:
    // XP2 declaration 0x2c90380
    PlayerStats(const GameCore::Player::Stats & stats);
    // No separate body
    ~PlayerStats();
    // XP2 declaration 0x2c903b0
    virtual void * QueryInterface(Types::GUID guidInterface);  // virtual slot 0
    // XP2 declaration 0x2c90420
    virtual int GetTotalCitiesLostToDisloyalty() const;  // virtual slot 2
    // XP2 declaration 0x2c90430
    virtual int GetTotalCitiesGainedFromDisloyalty() const;  // virtual slot 3
    // XP2 declaration 0x2c90440
    virtual int GetTotalNumberOfAlliancesFormed() const;  // virtual slot 4
    // XP2 declaration 0x2c90450
    virtual int GetTotalNumberOfEmergencyAlliancesFormed() const;  // virtual slot 5
    // XP2 declaration 0x2c90460
    virtual int GetTotalGovernorsAppointed() const;  // virtual slot 6
    // XP2 declaration 0x2c90470
    virtual int GetTotalGovernorAssignments() const;  // virtual slot 7
    // XP2 declaration 0x2c90480
    virtual int GetFertilityAddedByDroughts() const;  // virtual slot 8
    // XP2 declaration 0x2c90490
    virtual int GetTilesDamagedByDroughts() const;  // virtual slot 9
    // XP2 declaration 0x2c904a0
    virtual int GetPopulationLostByDroughts() const;  // virtual slot 10
    // XP2 declaration 0x2c904b0
    virtual int GetUnitsKilledByDroughts() const;  // virtual slot 11
    // XP2 declaration 0x2c904c0
    virtual int GetFertilityAddedByFloods() const;  // virtual slot 12
    // XP2 declaration 0x2c904d0
    virtual int GetTilesDamagedByFloods() const;  // virtual slot 13
    // XP2 declaration 0x2c904e0
    virtual int GetPopulationLostByFloods() const;  // virtual slot 14
    // XP2 declaration 0x2c904f0
    virtual int GetUnitsKilledByFloods() const;  // virtual slot 15
    // XP2 declaration 0x2c90500
    virtual int GetFertilityAddedByStorms() const;  // virtual slot 16
    // XP2 declaration 0x2c90510
    virtual int GetTilesDamagedByStorms() const;  // virtual slot 17
    // XP2 declaration 0x2c90520
    virtual int GetPopulationLostByStorms() const;  // virtual slot 18
    // XP2 declaration 0x2c90530
    virtual int GetUnitsKilledByStorms() const;  // virtual slot 19
    // XP2 declaration 0x2c90540
    virtual int GetFertilityAddedByVolcanos() const;  // virtual slot 20
    // XP2 declaration 0x2c90550
    virtual int GetTilesDamagedByVolcanos() const;  // virtual slot 21
    // XP2 declaration 0x2c90560
    virtual int GetPopulationLostByVolcanos() const;  // virtual slot 22
    // XP2 declaration 0x2c90570
    virtual int GetUnitsKilledByVolcanos() const;  // virtual slot 23
protected:
    // XP2 declaration 0x2c90410
    virtual void Destroy();  // virtual slot 1
private:
    uint m_uiRefCount;  // offset 0x8
protected:
    // XP2 declaration 0x2c905a0
    unsigned int IncrementReference();
    // XP2 declaration 0x2c905b0
    unsigned int DecrementReference();
    // No separate body
    unsigned int GetReferenceCount() const;
public:
    // XP2 declaration 0x2c90360
    static void operator delete(void * p);
    // XP2 declaration 0x2c90370
    static void * operator new(size_t bytes);
    const GameCore::Player::Stats & m_Stats;  // offset 0x10
};
}
#endif // XP2 scaffold
