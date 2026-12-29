#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.h"
#include <algorithm>

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_NationalParks.h"
#include "Reconstruction/inc/GameCore/GENERALIZEDASSIGNMENT_ALGORITHM/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/XP2/Common/Requirement_Results.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Tourism.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.h"
#include "au/GameCore/AI/RockBandAnalyzer.cpp.h"

namespace GameCore::AI {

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
                        GameCore::DistrictTypes toursimDistrict = GameCore::DistrictTypes::NO_DISTRICT;
                        GameCore::ImprovementTypes tourismImprovement = GameCore::ImprovementTypes::NO_IMPROVEMENT;
                        bool isNationalPark = false;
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
                            if (district)
                                toursimDistrict = district->GetType();
                            tourismImprovement = plot->GetImprovementType();
                            isNationalPark = GameCore::Game::NationalParks::Get().IsNationalPark(plot->GetLocation());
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
                if (analyzerInfo.Location().IsValid() &&
                    GameCore::Rules::Tourism::CanTourismBomb(
                        map->GetPlot(analyzerInfo.Location()), unit, res)) {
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
                    score -= GameCore::FixedPoint{
                        map->GetPlotDistance(unit->GetLocation(), analyzerInfo.Location()) * 2};
                    return score.AsInt();
                }
                return 0;
            };
            const auto unitWeight = [](unsigned int, unsigned int) { return 1u; };
            const auto plotCapacity = [](unsigned int) { return 1u; };
            // Linux XP2 RVA 0x2031fe0
            const auto assign = [&rockBandUnits, this](unsigned int unitIndex, int analyzerIndex,
                                                       int oldAnalyzerIndex, int) {
                const GameCore::Unit::Instance * const & unit = rockBandUnits[unitIndex];
                if (oldAnalyzerIndex >= 0) {
                    GameCore::AI::RockBandAnalysis & analyzerInfo =
                        m_analyzers->at(static_cast<std::uint64_t>(oldAnalyzerIndex));
                    analyzerInfo.BestUnit() = 0xffffffff;
                }
                GameCore::AI::RockBandAnalysis & analyzerInfo =
                    m_analyzers->at(static_cast<std::uint64_t>(analyzerIndex));
                analyzerInfo.BestUnit() = unit->GetID();
                return -1;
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
