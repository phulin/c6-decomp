#include "FixedPointT.inl"
#include "Types/Vector.inl"
#include "GameCore/AI/RockBandAnalyzer.hpp"
#include <algorithm>

#include "GameCore/AI/RockBandAnalysis.hpp"
#include "GameCore/BuildingTypes.hpp"
#include "GameCore/City/BuildingTypeArray.hpp"
#include "GameCore/City/Buildings.hpp"
#include "GameCore/City/CManager.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Game/NationalParks.hpp"
#include "GameCore/GENERALIZEDASSIGNMENT_ALGORITHM/Functions.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Requirements/Results.hpp"
#include "GameCore/Rules/Tourism.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/RockBand.hpp"

// Linux XP2 RVA 0x20362a0
void GameCore::AI::RockBandAnalyzer::ResetTurn() {
    this->m_isUpdated = false;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x202b690
RockBandAnalyzer::RockBandAnalyzer()
    : m_analyzers(nullptr), m_isUpdated(false) {}

// Linux XP2 RVA 0x202b6c0
void RockBandAnalyzer::Initialize(::Types::Vector<GameCore::AI::RockBandAnalysis, ::Types::LinearAlloc::Default<1, 0> > & analyzers, GameCore::PlayerTypes owner) {
    m_analyzers = &analyzers;
    m_owner = owner;
}

// Linux XP2 RVA 0x202b6d0
void RockBandAnalyzer::Execute(const uint32 nThreadID) {
    const GameCore::Map::Instance * const map = GameCore::Context::Globals::GetMap();
    if (m_analyzers) {
        m_analyzers->clear();
        const GameCore::Map::Player::Visibility::Instance & playerVis = map->GetPlayerVisibility(m_owner);
        for (int i = 0; i < map->GetPlotCount(); ++i) {
            if (playerVis.IsRevealed(i)) {
                const GameCore::Map::Plot::Instance * const plot = map->GetPlot(i);
                if (plot->GetOwner() != GameCore::PlayerTypes::NO_PLAYER && plot->GetOwner() != m_owner) {
                    if (GameCore::Player::Manager::GetInstance().IsMajor(plot->GetOwner())) {
                        GameCore::FixedPoint baseValue{0};
                        GameCore::City::BuildingTypeArray buildingList;
                        const GameCore::City::Instance * city =
                            GameCore::City::CManager::GetCity(plot->GetCityAttributes().GetOwningCity());
                        if (city) {
                            city->GetBuildings().GetBuildingsAtLocation(i, buildingList);
                            for (GameCore::BuildingTypes buildingType : buildingList) {
                                baseValue += GameCore::FixedPoint{
                                    GameCore::Rules::Tourism::GetTourismBombValueBuilding(buildingType)};
                            }
                            if (!plot->GetCityAttributes().IsDistrictPillaged() &&
                                plot->GetCityAttributes().IsWonderComplete()) {
                                baseValue += GameCore::FixedPoint{
                                    GameCore::Rules::Tourism::GetTourismBombValueWonders()};
                            }

                            const GameCore::District::Instance * district = city->GetDistricts().GetDistrictAt(i);
                            const GameCore::DistrictTypes toursimDistrict = district
                                ? district->GetType() : GameCore::DistrictTypes::NO_DISTRICT;
                            const GameCore::ImprovementTypes tourismImprovement = plot->GetImprovementType();
                            const GameCore::Game::NationalParks & nationalParks =
                                GameCore::Game::NationalParks::Get();
                            const bool isNationalPark = nationalParks.IsNationalPark(plot->GetLocation());
                            if (baseValue > GameCore::FixedPoint{0} ||
                                toursimDistrict != GameCore::DistrictTypes::NO_DISTRICT ||
                                tourismImprovement != GameCore::ImprovementTypes::NO_IMPROVEMENT ||
                                isNationalPark) {
                                m_analyzers->emplace_back().Initialize(
                                    plot->GetOwner(), plot->GetLocation(), baseValue, toursimDistrict,
                                    tourismImprovement, isNationalPark);
                            }
                        }
                    }
                }
            }
        }

        m_analyzers->resize(m_analyzers->size());
        ::Types::Vector<const GameCore::Unit::Instance *, ::Types::LinearAlloc::Default<1, 0> > rockBandUnits;
        const GameCore::Player::Instance & player = GameCore::Player::Manager::GetInstance().GetPlayer(m_owner);
        rockBandUnits.reserve(player.GetUnits().GetCount());
        for (const GameCore::Unit::Instance & unit : player.GetUnits()) {
            if (GameCore::Rules::Tourism::CanEverTourismBomb(&unit)) {
                rockBandUnits.push_back(&unit);
            }
        }

        if (rockBandUnits.size() > 0) {
            const auto setup = [](GameCore::GENERALIZEDASSIGNMENT_ALGORITHM::IntVector &) {};
            // Linux XP2 RVA 0x2031b40
            const auto profit = [&rockBandUnits, this, map](unsigned int unitIndex, unsigned int analyzerIndex, int) {
                const GameCore::Unit::Instance * const & unit = rockBandUnits[unitIndex];
                const GameCore::AI::RockBandAnalysis & analyzerInfo = m_analyzers->at(analyzerIndex);
                GameCore::Requirements::Results res;
                const GameCore::PlotCoord location = analyzerInfo.Location();
                if (location.IsValid()) {
                    const GameCore::Map::Plot::Instance * const plot = map->GetPlot(analyzerInfo.Location());
                    if (GameCore::Rules::Tourism::CanTourismBomb(plot, unit, res)) {
                        GameCore::FixedPoint score = analyzerInfo.BaseValue();
                        if (analyzerInfo.District() != GameCore::DistrictTypes::NO_DISTRICT) {
                            score += GameCore::FixedPoint{
                                unit->GetRockBand().GetModifiedTourismBombValueDistrict(analyzerInfo.District())};
                        }
                        if (analyzerInfo.Improvement() != GameCore::ImprovementTypes::NO_IMPROVEMENT) {
                            score += GameCore::FixedPoint{
                                unit->GetRockBand().GetModifiedRockbandLevelImprovement(analyzerInfo.Improvement())};
                        }
                        if (analyzerInfo.IsNationalPark()) {
                            score += GameCore::FixedPoint{
                                unit->GetRockBand().GetModifiedRockbandLevelNationaPark()};
                        }
                        if (map->GetPlot(analyzerInfo.Location())->IsNaturalWonder()) {
                            score += GameCore::FixedPoint{
                                unit->GetRockBand().GetModifiedRockbandLevelNaturalWonder()};
                        }

                        const GameCore::Player::Instance & opponent =
                            GameCore::Player::Manager::GetInstance().GetPlayer(analyzerInfo.Opponent());
                        score += GameCore::FixedPoint{opponent.GetCulture().GetStaycationers()};
                        const int distance = map->GetPlotDistance(unit->GetLocation(), analyzerInfo.Location());
                        score -= GameCore::FixedPoint{distance * 2};
                        return score.AsInt();
                    }
                }
                return 0;
            };
            const auto unitWeight = [](unsigned int, unsigned int) { return 1u; };
            const auto plotCapacity = [](unsigned int) { return 1u; };
            // Linux XP2 RVA 0x2031fe0
            const auto assign = [&rockBandUnits, this](unsigned int unitIndex, int analyzerIndex,
                                                       int oldAnalyzerIndex, int) -> GameCore::IDType & {
                const GameCore::Unit::Instance * const & unit = rockBandUnits[unitIndex];
                if (oldAnalyzerIndex >= 0) {
                    GameCore::AI::RockBandAnalysis & analyzerInfo =
                        m_analyzers->at(static_cast<unsigned long>(oldAnalyzerIndex));
                    analyzerInfo.BestUnit() = 0xffffffff;
                }
                GameCore::AI::RockBandAnalysis & analyzerInfo =
                    m_analyzers->at(static_cast<unsigned long>(analyzerIndex));
                return analyzerInfo.BestUnit() = unit->GetID();
            };
            // Linux XP2 RVA 0x2032180
            const auto singleKnapsack = [](GameCore::GENERALIZEDASSIGNMENT_ALGORITHM::IntVector weights,
                                           GameCore::GENERALIZEDASSIGNMENT_ALGORITHM::IntVector profits,
                                           unsigned int capacity) {
                GameCore::GENERALIZEDASSIGNMENT_ALGORITHM::IntVector selected;
                selected.assign(static_cast<unsigned int>(weights.size()), 0);
                if (capacity) {
                    const auto best = std::max_element(profits.begin(), profits.end());
                    if (best != profits.end() && *best > 0) {
                        selected[static_cast<unsigned int>(best - profits.begin())] = 1;
                    }
                }
                return selected;
            };
            GameCore::GENERALIZEDASSIGNMENT_ALGORITHM::IntVector assignments =
                GameCore::GENERALIZEDASSIGNMENT_ALGORITHM::generalized_assignment(
                    static_cast<unsigned int>(rockBandUnits.size()), static_cast<unsigned int>(m_analyzers->size()),
                    setup, profit, unitWeight, plotCapacity, assign, singleKnapsack, 1);
        }
    }
    m_isUpdated = true;
}
} // namespace GameCore::AI
