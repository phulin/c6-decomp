#pragma once

#if 0 // XP2 scaffold
// GameCore::Exports::GameSummary
namespace GameCore::Exports {
class GameSummary : public GameCore::Interfaces::IGameSummary1 {
public:
    // XP2 declaration 0x2c88e60
    GameSummary(GameCore::GameSummary::Instance * pkGameSummary);
    // XP2 declaration 0x2c88e90
    ~GameSummary();
    // XP2 declaration 0x2c88ea0
    virtual void * QueryInterface(Types::GUID guidInterface);  // virtual slot 0
    // XP2 declaration 0x2c88f10
    virtual GameCore::FixedPoint SumTurnDataForPlayer(GameCore::PlayerTypes player, uint turn, GameCore::GameSummary::DataSetType dataSet) const;  // virtual slot 2
    // XP2 declaration 0x2c88f40
    virtual GameCore::GameSummary::DataSetType GetDataSetCulture() const;  // virtual slot 3
    // XP2 declaration 0x2c88f60
    virtual GameCore::GameSummary::DataSetType GetDataSetTotalGold() const;  // virtual slot 4
    // XP2 declaration 0x2c88f80
    virtual GameCore::GameSummary::DataSetType GetDataSetTotalCitiesBuilt() const;  // virtual slot 5
    // XP2 declaration 0x2c88fa0
    virtual GameCore::GameSummary::DataSetType GetDataSetTotalDistrictsBuilt() const;  // virtual slot 6
    // XP2 declaration 0x2c88fc0
    virtual GameCore::GameSummary::DataSetType GetDataSetTotalWondersBuilt() const;  // virtual slot 7
    // XP2 declaration 0x2c88fe0
    virtual GameCore::GameSummary::DataSetType GetDataSetTotalBuildingsBuilt() const;  // virtual slot 8
    // XP2 declaration 0x2c89000
    virtual GameCore::GameSummary::DataSetType GetDataSetTotalCitiesCaptured() const;  // virtual slot 9
    // XP2 declaration 0x2c89020
    virtual GameCore::GameSummary::DataSetType GetDataSetTotalCitiesLost() const;  // virtual slot 10
    // XP2 declaration 0x2c89040
    virtual GameCore::GameSummary::DataSetType GetDataSetTotalCitiesDestroyed() const;  // virtual slot 11
    // XP2 declaration 0x2c89060
    virtual GameCore::GameSummary::DataSetType GetDataSetTotalWarsDeclared() const;  // virtual slot 12
    // XP2 declaration 0x2c89080
    virtual GameCore::GameSummary::DataSetType GetDataSetTotalWarsAgainstPlayer() const;  // virtual slot 13
    // XP2 declaration 0x2c890a0
    virtual GameCore::GameSummary::DataSetType GetDataSetTotalWarsWon() const;  // virtual slot 14
    // XP2 declaration 0x2c890c0
    virtual GameCore::GameSummary::DataSetType GetDataSetTotalCombats() const;  // virtual slot 15
    // XP2 declaration 0x2c890e0
    virtual GameCore::GameSummary::DataSetType GetDataSetTotalUnitsDestroyed() const;  // virtual slot 16
    // XP2 declaration 0x2c89100
    virtual GameCore::GameSummary::DataSetType GetDataSetTotalPlayerUnitsDestroyed() const;  // virtual slot 17
    // XP2 declaration 0x2c89120
    virtual GameCore::GameSummary::DataSetType GetDataSetTotalReligionsFounded() const;  // virtual slot 18
    // XP2 declaration 0x2c89140
    virtual GameCore::GameSummary::DataSetType GetDataSetTotalPantheonsFounded() const;  // virtual slot 19
    // XP2 declaration 0x2c89160
    virtual GameCore::GameSummary::DataSetType GetDataSetGreatPeopleEarned() const;  // virtual slot 20
protected:
    GameCore::GameSummary::Instance * m_pkGameSummary;  // offset 0x8
    // XP2 declaration 0x2c88f00
    virtual void Destroy();  // virtual slot 1
private:
    uint m_uiRefCount;  // offset 0x10
protected:
    // XP2 declaration 0x2c891c0
    unsigned int IncrementReference();
    // XP2 declaration 0x2c891d0
    unsigned int DecrementReference();
    // No separate body
    unsigned int GetReferenceCount() const;
public:
    // XP2 declaration 0x2c88e40
    static void operator delete(void * p);
    // XP2 declaration 0x2c88e50
    static void * operator new(size_t bytes);
};
}
#endif // XP2 scaffold
