#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Interfaces {

class IGameSummary1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c891a0
    static ::Types::GUID GetInterfaceId();
    virtual GameCore::FixedPoint SumTurnDataForPlayer(GameCore::PlayerTypes, uint, GameCore::GameSummary::DataSetType) const = 0;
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
