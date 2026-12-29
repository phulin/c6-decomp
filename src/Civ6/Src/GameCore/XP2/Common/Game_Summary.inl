#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Game_Summary.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Map.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"

#include "Civ6/Src/GameCore/Shared/GameSummary_NewRepository.parts/Repository.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Shared/GameSummary_Repository.parts/GameSummaryRepository.inl"
namespace GameCore::GameSummary {
inline GameCore::GameSummary::Repository & Instance::EditRepository() {
    return m_Repository;
}
}

namespace GameCore::GameSummary {
inline GameCore::GameSummary::DataSetType Instance::GetDataSetCulture() const {
    return m_CultureDataSet;
}
}
namespace GameCore::GameSummary {
inline GameCore::GameSummary::DataSetType Instance::GetDataSetTotalGold() const {
    return m_TotalGoldDataSet;
}
}
namespace GameCore::GameSummary {
inline GameCore::GameSummary::DataSetType Instance::GetDataSetTotalCitiesBuilt() const {
    return m_TotalCitiesBuiltDataSet;
}
}
namespace GameCore::GameSummary {
inline GameCore::GameSummary::DataSetType Instance::GetDataSetTotalDistrictsBuilt() const {
    return m_TotalDistrictsBuiltDataSet;
}
}
namespace GameCore::GameSummary {
inline GameCore::GameSummary::DataSetType Instance::GetDataSetTotalWondersBuilt() const {
    return m_TotalWondersBuiltDataSet;
}
}
namespace GameCore::GameSummary {
inline GameCore::GameSummary::DataSetType Instance::GetDataSetTotalBuildingsBuilt() const {
    return m_TotalBuildingsBuiltDataSet;
}
}
namespace GameCore::GameSummary {
inline GameCore::GameSummary::DataSetType Instance::GetDataSetTotalCitiesCaptured() const {
    return m_TotalCitiesCapturedDataSet;
}
}
namespace GameCore::GameSummary {
inline GameCore::GameSummary::DataSetType Instance::GetDataSetTotalCitiesLost() const {
    return m_TotalCitiesLostDataSet;
}
}
namespace GameCore::GameSummary {
inline GameCore::GameSummary::DataSetType Instance::GetDataSetTotalCitiesDestroyed() const {
    return m_TotalCitiesDestroyedDataSet;
}
}
namespace GameCore::GameSummary {
inline GameCore::GameSummary::DataSetType Instance::GetDataSetTotalWarsDeclared() const {
    return m_TotalWarsDeclaredDataSet;
}
}
namespace GameCore::GameSummary {
inline GameCore::GameSummary::DataSetType Instance::GetDataSetTotalWarsAgainstPlayer() const {
    return m_TotalWarsAgainstPlayerDataSet;
}
}
namespace GameCore::GameSummary {
inline GameCore::GameSummary::DataSetType Instance::GetDataSetTotalWarsWon() const {
    return m_TotalWarsWonDataSet;
}
}
namespace GameCore::GameSummary {
inline GameCore::GameSummary::DataSetType Instance::GetDataSetTotalCombats() const {
    return m_TotalCombatsDataSet;
}
}
namespace GameCore::GameSummary {
inline GameCore::GameSummary::DataSetType Instance::GetDataSetTotalUnitsDestroyed() const {
    return m_TotalUnitsDestroyedDataSet;
}
}
namespace GameCore::GameSummary {
inline GameCore::GameSummary::DataSetType Instance::GetDataSetTotalPlayerUnitsDestroyed() const {
    return m_TotalPlayerUnitsDestroyedDataSet;
}
}
namespace GameCore::GameSummary {
inline GameCore::GameSummary::DataSetType Instance::GetDataSetTotalReligionsFounded() const {
    return m_TotalReligionsFoundedDataSet;
}
}
namespace GameCore::GameSummary {
inline GameCore::GameSummary::DataSetType Instance::GetDataSetTotalPantheonsFounded() const {
    return m_TotalPantheonsFoundedDataSet;
}
}
namespace GameCore::GameSummary {
inline GameCore::GameSummary::DataSetType Instance::GetDataSetGreatPeopleEarned() const {
    return m_GreatPeopleEarnedDataSet;
}
}
namespace GameCore::GameSummary {
inline const GameCore::Shared::GameSummaryRepository & Instance::GetOldRepository() const {
    return m_OldRepository;
}
}
namespace GameCore::GameSummary {
inline GameCore::GameSummary::Repository & Instance::GetRepository() {
    return m_Repository;
}
}
namespace GameCore::GameSummary {
inline Instance::~Instance() = default;
}
