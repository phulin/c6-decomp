#include "GameCore/GameSummary/Instance.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Combat/Results.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/ReligionData.hpp"
#include "GameCore/GameSummary/Object.hpp"
#include "GameCore/Governor/Instance.hpp"
#include "GameCore/Message/Handle.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Unit/Instance.hpp"

namespace GameCore::GameSummary {

// Linux XP2 RVA 0x2645830
GameCore::GameSummary::Repository & Instance::EditRepository() {
    return m_Repository;
}

// Linux XP2 RVA 0x2a21ee0
Instance::Instance(GameCore::Game::Instance * pkParent)
    : m_pkParent(pkParent), m_bTransferredData(false) {}

// Linux XP2 RVA 0x2a23e70
GameCore::FixedPoint Instance::SumTurnDataForPlayer(GameCore::PlayerTypes player, uint turn, GameCore::GameSummary::DataSetType dataSet) const {
    return m_OldRepository.SumTurnDataForPlayer(dataSet, unsigned(player), turn);
}

// Linux XP2 RVA 0x2c891f0
GameCore::GameSummary::DataSetType Instance::GetDataSetCulture() const {
    return m_CultureDataSet;
}

// Linux XP2 RVA 0x2c89200
GameCore::GameSummary::DataSetType Instance::GetDataSetTotalGold() const {
    return m_TotalGoldDataSet;
}

// Linux XP2 RVA 0x2c89210
GameCore::GameSummary::DataSetType Instance::GetDataSetTotalCitiesBuilt() const {
    return m_TotalCitiesBuiltDataSet;
}

// Linux XP2 RVA 0x2c89220
GameCore::GameSummary::DataSetType Instance::GetDataSetTotalDistrictsBuilt() const {
    return m_TotalDistrictsBuiltDataSet;
}

// Linux XP2 RVA 0x2c89230
GameCore::GameSummary::DataSetType Instance::GetDataSetTotalWondersBuilt() const {
    return m_TotalWondersBuiltDataSet;
}

// Linux XP2 RVA 0x2c89240
GameCore::GameSummary::DataSetType Instance::GetDataSetTotalBuildingsBuilt() const {
    return m_TotalBuildingsBuiltDataSet;
}

// Linux XP2 RVA 0x2c89250
GameCore::GameSummary::DataSetType Instance::GetDataSetTotalCitiesCaptured() const {
    return m_TotalCitiesCapturedDataSet;
}

// Linux XP2 RVA 0x2c89260
GameCore::GameSummary::DataSetType Instance::GetDataSetTotalCitiesLost() const {
    return m_TotalCitiesLostDataSet;
}

// Linux XP2 RVA 0x2c89270
GameCore::GameSummary::DataSetType Instance::GetDataSetTotalCitiesDestroyed() const {
    return m_TotalCitiesDestroyedDataSet;
}

// Linux XP2 RVA 0x2c89280
GameCore::GameSummary::DataSetType Instance::GetDataSetTotalWarsDeclared() const {
    return m_TotalWarsDeclaredDataSet;
}

// Linux XP2 RVA 0x2c89290
GameCore::GameSummary::DataSetType Instance::GetDataSetTotalWarsAgainstPlayer() const {
    return m_TotalWarsAgainstPlayerDataSet;
}

// Linux XP2 RVA 0x2c892a0
GameCore::GameSummary::DataSetType Instance::GetDataSetTotalWarsWon() const {
    return m_TotalWarsWonDataSet;
}

// Linux XP2 RVA 0x2c892b0
GameCore::GameSummary::DataSetType Instance::GetDataSetTotalCombats() const {
    return m_TotalCombatsDataSet;
}

// Linux XP2 RVA 0x2c892c0
GameCore::GameSummary::DataSetType Instance::GetDataSetTotalUnitsDestroyed() const {
    return m_TotalUnitsDestroyedDataSet;
}

// Linux XP2 RVA 0x2c892d0
GameCore::GameSummary::DataSetType Instance::GetDataSetTotalPlayerUnitsDestroyed() const {
    return m_TotalPlayerUnitsDestroyedDataSet;
}

// Linux XP2 RVA 0x2c892e0
GameCore::GameSummary::DataSetType Instance::GetDataSetTotalReligionsFounded() const {
    return m_TotalReligionsFoundedDataSet;
}

// Linux XP2 RVA 0x2c892f0
GameCore::GameSummary::DataSetType Instance::GetDataSetTotalPantheonsFounded() const {
    return m_TotalPantheonsFoundedDataSet;
}

// Linux XP2 RVA 0x2c89300
GameCore::GameSummary::DataSetType Instance::GetDataSetGreatPeopleEarned() const {
    return m_GreatPeopleEarnedDataSet;
}

// Linux XP2 RVA 0x2cc0300
const GameCore::Shared::GameSummaryRepository & Instance::GetOldRepository() const {
    return m_OldRepository;
}

// Linux XP2 RVA 0x2cc3220
GameCore::GameSummary::Repository & Instance::GetRepository() {
    return m_Repository;
}

} // namespace GameCore::GameSummary
