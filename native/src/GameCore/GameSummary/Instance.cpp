#include "GameCore/GameSummary/Instance.hpp"
#include "GameCore/GameSummary/Repository.inl"
#include "GameCore/Shared/GameSummaryRepository.inl"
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

} // namespace GameCore::GameSummary

#include "GameCore/Game/Signals.hpp"
#include "GameCore/GameSummary/IDataProvider.hpp"
#include "GameCore/GameSummary/Registry.inl"
#include "GameCore/Game/Autoplay/Manager.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Configuration/Game/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "MSVC2012.inl"

#include <map>
#include <string>
#include <tuple>

namespace GameCore::GameSummary {

// Linux XP2 RVA 0x2a1f6b0
void Instance::InternalUpdateDataSetReferences(bool bFullCreate) {
    using CollectionType = Shared::GameSummaryRepository::CollectionType;
    using DataSetMapType = std::map<unsigned long,
        std::tuple<DataSetType *, std::string, std::string, std::string, bool,
                   CollectionType>>;
    std::MSVC2012::hash<std::string> hasher;

    m_CultureDataSet = Shared::GameSummaryRepository::InvalidDataSet;
    m_TotalGoldDataSet = Shared::GameSummaryRepository::InvalidDataSet;
    m_TotalCitiesBuiltDataSet = Shared::GameSummaryRepository::InvalidDataSet;
    m_TotalDistrictsBuiltDataSet = Shared::GameSummaryRepository::InvalidDataSet;
    m_TotalWondersBuiltDataSet = Shared::GameSummaryRepository::InvalidDataSet;
    m_TotalBuildingsBuiltDataSet = Shared::GameSummaryRepository::InvalidDataSet;
    m_TotalCitiesCapturedDataSet = Shared::GameSummaryRepository::InvalidDataSet;
    m_TotalCitiesLostDataSet = Shared::GameSummaryRepository::InvalidDataSet;
    m_TotalCitiesDestroyedDataSet = Shared::GameSummaryRepository::InvalidDataSet;
    m_TotalWarsDeclaredDataSet = Shared::GameSummaryRepository::InvalidDataSet;
    m_TotalWarsAgainstPlayerDataSet = Shared::GameSummaryRepository::InvalidDataSet;
    m_TotalWarsWonDataSet = Shared::GameSummaryRepository::InvalidDataSet;
    m_TotalCombatsDataSet = Shared::GameSummaryRepository::InvalidDataSet;
    m_TotalUnitsDestroyedDataSet = Shared::GameSummaryRepository::InvalidDataSet;
    m_TotalPlayerUnitsDestroyedDataSet = Shared::GameSummaryRepository::InvalidDataSet;
    m_TotalReligionsFoundedDataSet = Shared::GameSummaryRepository::InvalidDataSet;
    m_TotalPantheonsFoundedDataSet = Shared::GameSummaryRepository::InvalidDataSet;
    m_GreatPeopleEarnedDataSet = Shared::GameSummaryRepository::InvalidDataSet;
    m_ScorePerTurnDataSet = Shared::GameSummaryRepository::InvalidDataSet;
    m_SciencePerTurnDataSet = Shared::GameSummaryRepository::InvalidDataSet;
    m_FaithPerTurnDataSet = Shared::GameSummaryRepository::InvalidDataSet;
    m_EraScorePerTurnDataSet = Shared::GameSummaryRepository::InvalidDataSet;
    m_TotalGovernorsDataSet = Shared::GameSummaryRepository::InvalidDataSet;
    m_TotalGovernorTitlesDataSet = Shared::GameSummaryRepository::InvalidDataSet;

    DataSetMapType memberMap = {
        {std::piecewise_construct, std::forward_as_tuple(hasher("REPLAYDATASET_CULTURE")),
         std::forward_as_tuple(&m_CultureDataSet, "REPLAYDATASET_CULTURE",
             "LOC_HOF_GRAPH_PLAYER_CULTURE", "", true,
             CollectionType::DATA_TOTAL)},
        {std::piecewise_construct, std::forward_as_tuple(hasher("REPLAYDATASET_TOTALGOLD")),
         std::forward_as_tuple(&m_TotalGoldDataSet, "REPLAYDATASET_TOTALGOLD",
             "LOC_HOF_GRAPH_PLAYER_GOLD", "", true,
             CollectionType::DATA_TOTAL)},
        {std::piecewise_construct, std::forward_as_tuple(hasher("REPLAYDATASET_TOTALCITIESBUILT")),
         std::forward_as_tuple(&m_TotalCitiesBuiltDataSet, "REPLAYDATASET_TOTALCITIESBUILT",
             "LOC_HOF_GRAPH_PLAYER_CITIES_FOUNDED", "", true,
             CollectionType::DATA_DELTA)},
        {std::piecewise_construct, std::forward_as_tuple(hasher("REPLAYDATASET_TOTALDISTRICTSBUILT")),
         std::forward_as_tuple(&m_TotalDistrictsBuiltDataSet, "REPLAYDATASET_TOTALDISTRICTSBUILT",
             "LOC_HOF_GRAPH_PLAYER_DISTRICTS", "", true,
             CollectionType::DATA_DELTA)},
        {std::piecewise_construct, std::forward_as_tuple(hasher("REPLAYDATASET_TOTALWONDERSBUILT")),
         std::forward_as_tuple(&m_TotalWondersBuiltDataSet, "REPLAYDATASET_TOTALWONDERSBUILT",
             "LOC_HOF_GRAPH_PLAYER_WONDERS", "", true,
             CollectionType::DATA_DELTA)},
        {std::piecewise_construct, std::forward_as_tuple(hasher("REPLAYDATASET_TOTALBUILDINGSBUILT")),
         std::forward_as_tuple(&m_TotalBuildingsBuiltDataSet, "REPLAYDATASET_TOTALBUILDINGSBUILT",
             "LOC_HOF_GRAPH_PLAYER_BUILDINGS", "", true,
             CollectionType::DATA_DELTA)},
        {std::piecewise_construct, std::forward_as_tuple(hasher("REPLAYDATASET_TOTALCITIESCAPTURED")),
         std::forward_as_tuple(&m_TotalCitiesCapturedDataSet, "REPLAYDATASET_TOTALCITIESCAPTURED",
             "LOC_HOF_GRAPH_PLAYER_CITIES_CAPTURED", "", true,
             CollectionType::DATA_DELTA)},
        {std::piecewise_construct, std::forward_as_tuple(hasher("REPLAYDATASET_TOTALCITIESLOST")),
         std::forward_as_tuple(&m_TotalCitiesLostDataSet, "REPLAYDATASET_TOTALCITIESLOST",
             "LOC_HOF_GRAPH_PLAYER_CITIES_LOST", "", true,
             CollectionType::DATA_DELTA)},
        {std::piecewise_construct, std::forward_as_tuple(hasher("REPLAYDATASET_TOTALCITIESDESTROYED")),
         std::forward_as_tuple(&m_TotalCitiesDestroyedDataSet, "REPLAYDATASET_TOTALCITIESDESTROYED",
             "LOC_REPLAYDATASET_TOTALCITIESDESTROYED_NAME", "", true,
             CollectionType::DATA_DELTA)},
        {std::piecewise_construct, std::forward_as_tuple(hasher("REPLAYDATASET_TOTALWARSDECLARED")),
         std::forward_as_tuple(&m_TotalWarsDeclaredDataSet, "REPLAYDATASET_TOTALWARSDECLARED",
             "LOC_HOF_GRAPH_PLAYER_WARS_DECLARED", "", true,
             CollectionType::DATA_DELTA)},
        {std::piecewise_construct, std::forward_as_tuple(hasher("REPLAYDATASET_TOTALWARSAGAINSTPLAYER")),
         std::forward_as_tuple(&m_TotalWarsAgainstPlayerDataSet, "REPLAYDATASET_TOTALWARSAGAINSTPLAYER",
             "LOC_HOF_GRAPH_PLAYER_WARS_RECEIVED", "", true,
             CollectionType::DATA_DELTA)},
        {std::piecewise_construct, std::forward_as_tuple(hasher("REPLAYDATASET_TOTALWARSWON")),
         std::forward_as_tuple(&m_TotalWarsWonDataSet, "REPLAYDATASET_TOTALWARSWON",
             "LOC_REPLAYDATASET_TOTALWARSWON_NAME", "", false,
             CollectionType::DATA_DELTA)},
        {std::piecewise_construct, std::forward_as_tuple(hasher("REPLAYDATASET_TOTALCOMBATS")),
         std::forward_as_tuple(&m_TotalCombatsDataSet, "REPLAYDATASET_TOTALCOMBATS",
             "LOC_HOF_GRAPH_PLAYER_COMBATS", "", true,
             CollectionType::DATA_DELTA)},
        {std::piecewise_construct, std::forward_as_tuple(hasher("REPLAYDATASET_TOTALUNITSDESTROYED")),
         std::forward_as_tuple(&m_TotalUnitsDestroyedDataSet, "REPLAYDATASET_TOTALUNITSDESTROYED",
             "LOC_HOF_GRAPH_PLAYER_UNITS_KILLED", "", true,
             CollectionType::DATA_DELTA)},
        {std::piecewise_construct, std::forward_as_tuple(hasher("REPLAYDATASET_TOTALPLAYERUNITSDESTROYED")),
         std::forward_as_tuple(&m_TotalPlayerUnitsDestroyedDataSet, "REPLAYDATASET_TOTALPLAYERUNITSDESTROYED",
             "LOC_HOF_GRAPH_PLAYER_UNITS_LOST", "", true,
             CollectionType::DATA_DELTA)},
        {std::piecewise_construct, std::forward_as_tuple(hasher("REPLAYDATASET_TOTALRELIGIONSFOUNDED")),
         std::forward_as_tuple(&m_TotalReligionsFoundedDataSet, "REPLAYDATASET_TOTALRELIGIONSFOUNDED",
             "LOC_REPLAYDATASET_TOTALRELIGIONSFOUNDED_NAME", "", true,
             CollectionType::DATA_DELTA)},
        {std::piecewise_construct, std::forward_as_tuple(hasher("REPLAYDATASET_TOTALPANTHEONSFOUNDED")),
         std::forward_as_tuple(&m_TotalPantheonsFoundedDataSet, "REPLAYDATASET_TOTALPANTHEONSFOUNDED",
             "LOC_REPLAYDATASET_TOTALPANTHEONSFOUNDED_NAME", "", false,
             CollectionType::DATA_DELTA)},
        {std::piecewise_construct, std::forward_as_tuple(hasher("REPLAYDATASET_GREATPEOPLEEARNED")),
         std::forward_as_tuple(&m_GreatPeopleEarnedDataSet, "REPLAYDATASET_GREATPEOPLEEARNED",
             "LOC_HOF_GRAPH_PLAYER_GREAT_PEOPLE", "", true,
             CollectionType::DATA_DELTA)},
        {std::piecewise_construct, std::forward_as_tuple(hasher("REPLAYDATASET_SCOREPERTURN")),
         std::forward_as_tuple(&m_ScorePerTurnDataSet, "REPLAYDATASET_SCOREPERTURN",
             "LOC_HOF_GRAPH_PLAYER_SCORE", "", true,
             CollectionType::DATA_TOTAL)},
        {std::piecewise_construct, std::forward_as_tuple(hasher("REPLAYDATASET_SCIENCEPERTURN")),
         std::forward_as_tuple(&m_SciencePerTurnDataSet, "REPLAYDATASET_SCIENCEPERTURN",
             "LOC_HOF_GRAPH_PLAYER_SCIENCE", "", true,
             CollectionType::DATA_TOTAL)},
        {std::piecewise_construct, std::forward_as_tuple(hasher("REPLAYDATASET_FAITHPERTURN")),
         std::forward_as_tuple(&m_FaithPerTurnDataSet, "REPLAYDATASET_FAITHPERTURN",
             "LOC_HOF_GRAPH_PLAYER_FAITH", "", true,
             CollectionType::DATA_TOTAL)},
        {std::piecewise_construct, std::forward_as_tuple(hasher("REPLAYDATASET_ERASCORE")),
         std::forward_as_tuple(&m_EraScorePerTurnDataSet, "REPLAYDATASET_ERASCORE",
             "LOC_HOF_GRAPH_PLAYER_ERASCORE", "", true,
             CollectionType::DATA_TOTAL)},
        {std::piecewise_construct, std::forward_as_tuple(hasher("REPLAYDATASET_GOVERNORS")),
         std::forward_as_tuple(&m_TotalGovernorsDataSet, "REPLAYDATASET_GOVERNORS",
             "LOC_REPLAYDATASET_GOVERNORS_NAME", "", true,
             CollectionType::DATA_DELTA)},
        {std::piecewise_construct, std::forward_as_tuple(hasher("REPLAYDATASET_GOVERNORTITLES")),
         std::forward_as_tuple(&m_TotalGovernorTitlesDataSet, "REPLAYDATASET_GOVERNORTITLES",
             "LOC_REPLAYDATASET_GOVERNORTITLES_NAME", "", true,
             CollectionType::DATA_DELTA)}
    };

    if (!bFullCreate) {
        uint dataSetLength = m_OldRepository.GetDataSetCount();
        for (uint dataSetIdx = 0; dataSetIdx < dataSetLength; ++dataSetIdx) {
            const char * dataSetName = m_OldRepository.GetDataSetName(dataSetIdx);
            auto findMember = memberMap.find(hasher(std::string(dataSetName)));
            if (findMember == memberMap.end()) continue;
            DataSetType& setDetails = *std::get<0>(findMember->second);
            if (m_OldRepository.UpdateDataSetDisplayInfo(
                    dataSetIdx, std::get<2>(findMember->second),
                    std::get<3>(findMember->second), std::get<4>(findMember->second),
                    std::get<5>(findMember->second)))
                setDetails = dataSetIdx;
        }
    }

    for (auto createSet : memberMap) {
        DataSetType& setDetails = *std::get<0>(createSet.second);
        if (setDetails == Shared::GameSummaryRepository::InvalidDataSet)
            setDetails = m_OldRepository.AddDataSet(
                std::get<1>(createSet.second), std::get<2>(createSet.second),
                std::get<3>(createSet.second), std::get<4>(createSet.second),
                std::get<5>(createSet.second));
    }
}

// Linux XP2 RVA 0x2a21f40
void Instance::Initialize() {
    if (!m_pkParent) return;
    m_bTransferredData = false;

    Listen(m_pkParent->GetSignals().PlayerDefeated.Subscribe(
        [this](GameCore::PlayerTypes player, GameCore::DefeatTypes) {
            if (GameCore::Game::Autoplay::Manager::IsActive()) return;
            if (GameCore::Context::Globals::GetConfiguration()->GetGameMode()
                == GameCore::Configuration::GameModeTypes::HOTSEAT) {
                const auto& aliveMajors = m_pkParent->GetPlayerManager().GetAliveMajors();
                for (GameCore::Player::Instance * aliveMajor : aliveMajors) {
                    if (!aliveMajor || aliveMajor->GetID() == player) continue;
                    if (aliveMajor->IsHuman() && aliveMajor->IsAlive()) return;
                }
            } else if (m_pkParent->GetLocalPlayer() != player) {
                return;
            }
            TransferDataToHallofFame();
        }));
    Listen(m_pkParent->GetSignals().TeamVictorious.Subscribe(
        [this](GameCore::TeamTypes, GameCore::VictoryTypes) {
            if (!GameCore::Game::Autoplay::Manager::IsActive())
                TransferDataToHallofFame();
        }));
    Listen(m_pkParent->GetSignals().OnGameTurnStarted.Subscribe(
        [this](uint turn) { GatherPerTurnStatistics(turn); }));
    Listen(m_pkParent->GetSignals().OnCityBuilt.Subscribe(
        [this](GameCore::City::Instance * city, bool) { OnCityBuilt(city); }));
    Listen(m_pkParent->GetSignals().OnBuildingConstructed.Subscribe(
        [this](GameCore::City::Instance * city, GameCore::BuildingTypes building,
               int plot, bool originalConstruction) {
            OnBuildingConstructed(city, building, plot, originalConstruction);
        }));
    Listen(m_pkParent->GetSignals().OnDistrictConstructed.Subscribe(
        [this](GameCore::District::Instance * district, bool) {
            OnDistrictConstructed(district);
        }));
    Listen(m_pkParent->GetSignals().OnCityConquered.Subscribe(
        [this](GameCore::PlayerTypes player, const GameCore::City::Instance * city) {
            OnCityConquered(player, city);
        }));
    Listen(m_pkParent->GetSignals().OnCityLiberated.Subscribe(
        [this](GameCore::PlayerTypes player, const GameCore::City::Instance * city) {
            OnCityLiberated(player, city);
        }));
    Listen(m_pkParent->GetSignals().OnCityRazed.Subscribe(
        [this](GameCore::PlayerTypes player, GameCore::City::Instance * city) {
            OnCityRazed(player, city);
        }));
    Listen(m_pkParent->GetSignals().OnWarDeclared.Subscribe(
        [this](GameCore::Player::Instance * attacker, GameCore::Player::Instance * defender,
               GameCore::WarTypes warType, bool) {
            OnWarDeclared(attacker, defender, warType);
        }));
    Listen(m_pkParent->GetSignals().OnCombatOccurred.Subscribe(
        [this](const GameCore::Combat::Results& result) { OnCombatOccurred(result); }));
    Listen(m_pkParent->GetSignals().OnReligionFounded.Subscribe(
        [this](GameCore::PlayerTypes player, GameCore::ReligionTypes religion) {
            OnReligionFounded(player, religion);
        }));
    Listen(m_pkParent->GetSignals().OnPantheonFounded.Subscribe(
        [this](GameCore::PlayerTypes player, GameCore::BeliefTypes belief) {
            OnPantheonFounded(player, belief);
        }));
    Listen(m_pkParent->GetSignals().OnGreatPersonCreated.Subscribe(
        [this](GameCore::Unit::Instance * unit,
               GameCore::GreatPersonIndividualTypes individual,
               GameCore::YieldTypes, int) {
            OnGreatPersonCreated(unit, individual);
        }));
    Listen(m_pkParent->GetSignals().OnCityRenamed.Subscribe(
        [this](const GameCore::City::Instance& city) { OnCityNameChanged(city); }));
    Listen(m_pkParent->GetSignals().OnGovernorAppointed.Subscribe(
        [this](const GameCore::Governor::Instance * governor) {
            OnGovernorAppointed(governor);
        }));
    Listen(m_pkParent->GetSignals().OnGovernorPromoted.Subscribe(
        [this](const GameCore::Governor::Instance * governor,
               GameCore::GovernorPromotionTypes promotion) {
            OnGovernorPromoted(governor, promotion);
        }));

    InternalUpdateDataSetReferences(true);
    auto& types = Registry<IDataProvider>::GetTypes();
    for (auto& type : types) type->Initialize(this);
}

// Linux XP2 RVA 0x2a23a70
void Instance::Uninitialize() {
    auto& types = Registry<IDataProvider>::GetTypes();
    for (auto& type : types) type->Shutdown();
    for (auto& handle : m_SignalHandles) handle.Unsubscribe();
    m_OldRepository.ClearDataSets();
}

// Linux XP2 RVA 0x2a25e90
Instance::~Instance() = default;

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
