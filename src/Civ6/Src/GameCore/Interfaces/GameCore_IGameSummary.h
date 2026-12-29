#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.h"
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

inline ::Types::GUID IGameSummary1::GetInterfaceId() {
    static const ::Types::GUID id = {0x751fa60f, 0x4805, 0x4252,
            {0x9f, 0x9d, 0x62, 0xaa, 0x2d, 0xd6, 0xde, 0x4c}};
    return id;
}
}
