#pragma once

#if 0 // XP2 scaffold
// GameCore::Interfaces::IGameSummary1
namespace GameCore::Interfaces {
class IGameSummary1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c89180
    IGameSummary1();
    // XP2 declaration 0x2c891a0
    static Types::GUID GetInterfaceId();
    // No separate body
    virtual GameCore::FixedPoint SumTurnDataForPlayer(GameCore::PlayerTypes, uint, GameCore::GameSummary::DataSetType) const = 0;  // virtual slot 2
    // No separate body
    virtual GameCore::GameSummary::DataSetType GetDataSetCulture() const = 0;  // virtual slot 3
    // No separate body
    virtual GameCore::GameSummary::DataSetType GetDataSetTotalGold() const = 0;  // virtual slot 4
    // No separate body
    virtual GameCore::GameSummary::DataSetType GetDataSetTotalCitiesBuilt() const = 0;  // virtual slot 5
    // No separate body
    virtual GameCore::GameSummary::DataSetType GetDataSetTotalDistrictsBuilt() const = 0;  // virtual slot 6
    // No separate body
    virtual GameCore::GameSummary::DataSetType GetDataSetTotalWondersBuilt() const = 0;  // virtual slot 7
    // No separate body
    virtual GameCore::GameSummary::DataSetType GetDataSetTotalBuildingsBuilt() const = 0;  // virtual slot 8
    // No separate body
    virtual GameCore::GameSummary::DataSetType GetDataSetTotalCitiesCaptured() const = 0;  // virtual slot 9
    // No separate body
    virtual GameCore::GameSummary::DataSetType GetDataSetTotalCitiesLost() const = 0;  // virtual slot 10
    // No separate body
    virtual GameCore::GameSummary::DataSetType GetDataSetTotalCitiesDestroyed() const = 0;  // virtual slot 11
    // No separate body
    virtual GameCore::GameSummary::DataSetType GetDataSetTotalWarsDeclared() const = 0;  // virtual slot 12
    // No separate body
    virtual GameCore::GameSummary::DataSetType GetDataSetTotalWarsAgainstPlayer() const = 0;  // virtual slot 13
    // No separate body
    virtual GameCore::GameSummary::DataSetType GetDataSetTotalWarsWon() const = 0;  // virtual slot 14
    // No separate body
    virtual GameCore::GameSummary::DataSetType GetDataSetTotalCombats() const = 0;  // virtual slot 15
    // No separate body
    virtual GameCore::GameSummary::DataSetType GetDataSetTotalUnitsDestroyed() const = 0;  // virtual slot 16
    // No separate body
    virtual GameCore::GameSummary::DataSetType GetDataSetTotalPlayerUnitsDestroyed() const = 0;  // virtual slot 17
    // No separate body
    virtual GameCore::GameSummary::DataSetType GetDataSetTotalReligionsFounded() const = 0;  // virtual slot 18
    // No separate body
    virtual GameCore::GameSummary::DataSetType GetDataSetTotalPantheonsFounded() const = 0;  // virtual slot 19
    // No separate body
    virtual GameCore::GameSummary::DataSetType GetDataSetGreatPeopleEarned() const = 0;  // virtual slot 20
};
}
#endif // XP2 scaffold
