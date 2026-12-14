#pragma once

#include "xp2/types.hpp"
#include "GameCore/Interfaces/ICvUnknown.hpp"

namespace GameCore::Interfaces {

class IGameSummary1 : public GameCore::Interfaces::ICvUnknown {
public:
    IGameSummary1();
    static ::Types::GUID GetInterfaceId();

    virtual GameCore::FixedPoint SumTurnDataForPlayer(GameCore::PlayerTypes player, unsigned int turn, GameCore::GameSummary::DataSetType dataSet) const = 0;
    virtual GameCore::GameSummary::DataSetType GetDataSetCulture() const = 0;
    virtual GameCore::GameSummary::DataSetType GetDataSetTotalGold() const = 0;
    virtual GameCore::GameSummary::DataSetType GetDataSetTotalCitiesBuilt() const = 0;
    virtual GameCore::GameSummary::DataSetType GetDataSetTotalDistrictsBuilt() const = 0;
    virtual GameCore::GameSummary::DataSetType GetDataSetTotalWondersBuilt() const = 0;
    virtual GameCore::GameSummary::DataSetType GetDataSetTotalBuildingsBuilt() const = 0;
    virtual GameCore::GameSummary::DataSetType GetDataSetTotalCitiesCaptured() const = 0;
    virtual GameCore::GameSummary::DataSetType GetDataSetTotalCitiesLost() const = 0;
    virtual GameCore::GameSummary::DataSetType GetDataSetTotalCitiesDestroyed() const = 0;
    virtual GameCore::GameSummary::DataSetType GetDataSetTotalWarsDeclared() const = 0;
    virtual GameCore::GameSummary::DataSetType GetDataSetTotalWarsAgainstPlayer() const = 0;
    virtual GameCore::GameSummary::DataSetType GetDataSetTotalWarsWon() const = 0;
    virtual GameCore::GameSummary::DataSetType GetDataSetTotalCombats() const = 0;
    virtual GameCore::GameSummary::DataSetType GetDataSetTotalUnitsDestroyed() const = 0;
    virtual GameCore::GameSummary::DataSetType GetDataSetTotalPlayerUnitsDestroyed() const = 0;
    virtual GameCore::GameSummary::DataSetType GetDataSetTotalReligionsFounded() const = 0;
    virtual GameCore::GameSummary::DataSetType GetDataSetTotalPantheonsFounded() const = 0;
    virtual GameCore::GameSummary::DataSetType GetDataSetGreatPeopleEarned() const = 0;
};

} // namespace GameCore::Interfaces
