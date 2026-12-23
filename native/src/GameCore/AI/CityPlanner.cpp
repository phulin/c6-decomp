#include "GameAttribute.inl"
#include "Types/VectorLifetime.inl"
#include "Types/Vector.inl"
#include "FixedPointT.inl"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/AI/CityPlanner.hpp"
#include "GameCore/AI/CityKnowledge.hpp"
#include "GameCore/AI/SiteEvaluators/EvalFunc.hpp"
#include "AutoVariableString.hpp"
#include "GameAttribute.hpp"
#include "GameCore/AI/CitySettleSiteEvaluation.hpp"
#include "GameCore/AI/CitySiteEvaluation.hpp"
#include "GameCore/AI/GlobalAi.hpp"
#include "GameCore/AI/InfluenceMap.hpp"
#include "GameCore/AI/PlotEvaluation.hpp"
#include "GameCore/AI/SettleScoreInformation.hpp"
#include "GameCore/AI/Targets.hpp"
#include "GameCore/City/CulturalIdentity.hpp"
#include "GameCore/City/Placement.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definition/Leader.hpp"
#include "GameCore/Definition/PlotEvalCondition.hpp"
#include "GameCore/Definition/Resource.hpp"
#include "GameCore/Definition/Utility.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Functions.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Resources.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "String/Basic.hpp"

// Linux XP2 RVA 0x2127bd0
int GameCore::AI::CityPlanner::GetExpansionScore() const {
    return m_expansionScore;
}

// Linux XP2 RVA 0x21d6600
int GameCore::AI::CityPlanner::GetTurnsSinceLastCityFounding() const {
    return m_turnsSinceCityFounding;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x211ea90
void CityPlanner::Initialize(GameCore::Player::Instance * player) {
    Uninitialize();
    m_player = player;
    m_turnsSinceCityFounding = 0;
    if (GlobalAi::HasAiPersonality(player)) {
        const LeaderTypes leaderType = GlobalAi::GetLeaderType(player);
        auto & wonderHandler = Context::Globals::GetGame()->GetGlobalAi().GetWondersHandler();
        auto & districtHandler = Context::Globals::GetGame()->GetGlobalAi().GetDistrictsHandler();
        auto & specializationHandler = Context::Globals::GetGame()->GetGlobalAi().GetCitySpecializationHandler();
        auto & settlePreferenceHandler = Context::Globals::GetGame()->GetGlobalAi().GetCitySiteHandler();
        if (leaderType != LeaderTypes{-1}) {
            const auto * leader = Definitions::GetLeaderDefinitions().At(static_cast<unsigned int>(leaderType));
            const char * leaderName = leader->GetLeaderType();
            wonderHandler.ExecuteLeaderQuery(m_wonderPreferences, leaderName,
                m_player->GetCivilizationType(), m_player->GetHandicap());
            districtHandler.ExecuteLeaderQuery(m_districtPreferences, leaderName,
                m_player->GetCivilizationType(), m_player->GetHandicap());
            specializationHandler.ExecuteLeaderQuery(m_defaultCitySpecializationOffsets, leaderName,
                m_player->GetCivilizationType(), m_player->GetHandicap());
            settlePreferenceHandler.ExecuteLeaderQuery(m_settlePreferences, leaderName,
                m_player->GetCivilizationType(), m_player->GetHandicap());
        } else {
            m_wonderPreferences.assign(Definitions::GetBuildingDefinitions().GetCount(), 0);
            m_districtPreferences.assign(Definitions::GetDistrictDefinitions().GetCount(), 0);
        }
    }
    m_expansionScore = 0;
}

// Linux XP2 RVA 0x1fe2510
GameCore::AI::BuildingPreference CityPlanner::GetDistrictPreference(GameCore::DistrictTypes district) const {
    if (m_districtPreferences[static_cast<unsigned long>(district)] > 0)
        return BuildingPreference::FAVORED;
    return static_cast<BuildingPreference>(m_districtPreferences[static_cast<unsigned long>(district)] >> 31);
}

// Linux XP2 RVA 0x1fe5030
GameCore::AI::BuildingPreference CityPlanner::GetWonderPreference(GameCore::BuildingTypes wonder) const {
    if (m_wonderPreferences[static_cast<unsigned long>(wonder)] > 0)
        return BuildingPreference::FAVORED;
    return static_cast<BuildingPreference>(m_wonderPreferences[static_cast<unsigned long>(wonder)] >> 31);
}

// Linux XP2 RVA 0x21127e0
::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > & CityPlanner::EditDistrictPreferences() {
    return m_districtPreferences;
}

// Linux XP2 RVA 0x211ee60
CityPlanner::CityPlanner()
    : m_player(nullptr) {}

// Linux XP2 RVA 0x211eee0
CityPlanner::~CityPlanner() {
    Uninitialize();
}

// Linux XP2 RVA 0x211ef20
void CityPlanner::Uninitialize() {
    m_settlePreferences.clear();
}

// Linux XP2 RVA 0x211f030
void CityPlanner::DoTurnActivate(int turnLimit, int settlementDecrement) {
    const int previous = m_turnsSinceCityFounding;
    m_turnsSinceCityFounding = int(unsigned(previous) + 1);
    if (previous >= turnLimit) {
        m_expansionScore = std::max(int(unsigned(m_expansionScore) - settlementDecrement), settlementDecrement);
        m_turnsSinceCityFounding = 0;
    }
}

// Linux XP2 RVA 0x211f060
void CityPlanner::InitializeCityPriorities(
    const ::Types::Vector<FixedPointT<8>, ::Types::LinearAlloc::Default<1, 0> >& yieldAdvantages,
    ::Types::Vector<FixedPointT<8>, ::Types::LinearAlloc::Default<1, 0> >& yieldPreferences) const {
    ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > yieldPriorityList;
    yieldPriorityList.reserve(yieldAdvantages.size());
    for (const FixedPointT<8>& curAdvantage : yieldAdvantages) {
        int& priority = yieldPriorityList.emplace_back();
        priority = 0;
        for (const FixedPointT<8>& compareAdvantage : yieldAdvantages) {
            if (compareAdvantage > curAdvantage) ++priority;
        }
    }

    yieldPreferences.assign(yieldAdvantages.size(), FixedPointT<8>(0));
    for (uint i = 0; i < yieldAdvantages.size(); ++i) {
        if (yieldPriorityList[i] == 0) {
            yieldPreferences[i] = 0.1f;
        } else if (yieldPriorityList[i] == yieldPriorityList.size() - 1) {
            yieldPreferences[i] = -0.1f;
        }
    }
}

// Linux XP2 RVA 0x211f220
bool CityPlanner::EvaluateSettleLocation(
    const GameCore::Map::Plot::Instance * plot,
    GameCore::AI::CitySettleSiteEvaluation & evaluation,
    GameCore::AI::PlotEvaluation & scratchpad) const {
    scratchpad.Reset();
    evaluation.Location = plot->GetLocation();
    evaluation.Score = 0;

    const GameCore::PlayerTypes playerId = m_player->GetID();
    const auto & visibility = Context::Globals::GetPlayerVisibility(playerId);
    if (!plot || !visibility.IsRevealed(plot->GetLocation())) return false;

    if (!GameCore::City::Placement::IsValidFoundLocation(playerId, plot->GetLocation())) return false;

    scratchpad.Continent = plot->GetContinentType();
    if (plot->IsCoastalLand(-1)) scratchpad.IsCoastal = true;
    if (plot->IsFreshWater()) scratchpad.HasFreshWater = true;

    const auto * map = Context::Globals::GetMap();
    bool firstCity = true;
    for (const auto & city : m_player->GetCities().GetList()) {
        const int distance = map->GetPlotDistance(city.GetLocation(), plot->GetLocation());
        if (firstCity || distance < scratchpad.MyNearestCity) {
            scratchpad.MyNearestCity = distance;
            firstCity = false;
        }
    }

    const GameCore::Player::Diplomacy & playerDiplomacy = m_player->GetDiplomacy();
    const int incursionDistance = Context::Globals::GetParameters()->CITY_MIN_DISTANCE_FOR_INCURSION();
    for (const auto & knownCity : m_player->GetTargets().GetKnowledgeBase().GetKnownCities()) {
        if (playerDiplomacy.IsPromiseMade(
                knownCity.GetOwner(), GameCore::PromiseTypes{0xfadf5055u}, nullptr, nullptr, nullptr) &&
            map->GetPlotDistance(plot->GetLocation(), knownCity.GetLocation()) < incursionDistance)
            return false;
    }

    scratchpad.Danger = m_player->GetInfluenceMap().GetInfluence(plot->GetIndex());
    GameCore::Player::Instance * const player = m_player;
    scratchpad.CulturalPressure = GameCore::City::CulturalIdentity::CalculateLoyaltyPerTurnAtPlot(
        player->GetID(), evaluation.Location, false).AsInt();

    map->IterateNeighbors(plot, 5,
        // Linux XP2 RVA 0x2124190
        [&visibility, &scratchpad, map, plot, player, playerId](
            const GameCore::Map::Plot::Instance * cell) {
            if (!visibility.IsRevealed(cell->GetLocation())) return;

            const int distance = map->GetPlotDistance(cell->GetLocation(), plot->GetLocation());
            if (cell->GetOwner() != GameCore::PlayerTypes{-1}) {
                if (cell->GetOwner() != playerId) {
                    if (cell->IsCity())
                        scratchpad.NearestEnemyCity = std::min(distance, scratchpad.NearestEnemyCity);
                    return;
                }
            }
            if (!distance || distance > Context::Globals::GetParameters()->CITY_MIN_RANGE()) return;

            ++scratchpad.NumTerrains[static_cast<int>(cell->GetTerrainType())];
            for (const auto & yield : Definitions::GetYieldDefinitions()) {
                const int index = yield->GetCollectionIndex();
                const int amount = cell->GetYield(static_cast<GameCore::YieldTypes>(index), playerId, true);
                scratchpad.FullCityYield[index] += amount;
                if (distance == 1) scratchpad.InnerRingYield[index] += amount;
            }

            const auto feature = cell->GetFeatureType();
            if (distance <= 2 && feature != GameCore::FeatureTypes{-1})
                ++scratchpad.NumFeatures[static_cast<unsigned long>(feature)];

            const auto resource = player->GetResources().GetVisibleResource(cell->GetResourceType());
            if (resource == GameCore::ResourceTypes{-1}) return;

            const int count = cell->GetResourceCount();
            scratchpad.NumResources[static_cast<unsigned long>(resource)] += count;
            if (distance != 1) return;

            if (!player->GetResources().GetResourceAmount(
                    resource, GameCore::ResourceOwnershipTypes::RESOURCE_OWNERSHIP_OWNED, true) &&
                !Definition::Utility::IsResourceBonus(resource))
                ++scratchpad.NewResourcesInInnerRing;
            scratchpad.NumResourcesInnerRing[static_cast<unsigned long>(resource)] += cell->GetResourceCount();
        });

    scratchpad.IsValid = true;
    evaluation.Score = ScorePlot(scratchpad, nullptr).Value();
    return evaluation.Score > GameCore::FixedPoint{0};
}

namespace SiteEvaluators {
std::array<EvalFunc, 12> evalFunctions{{
    // Linux XP2 RVA 0x21244a0
    [](const CitySiteEvaluation & eval, const PlotEvaluation & plot, const GameCore::Player::Instance &) {
        if (eval.ThresholdValue > 0) {
            return plot.NearestEnemyCity < eval.ThresholdValue ? -9999 : 0;
        } else {
            return eval.Value * plot.NearestEnemyCity;
        }
    },
    // Linux XP2 RVA 0x2124590
    [](const CitySiteEvaluation & eval, const PlotEvaluation & plot, const GameCore::Player::Instance &) {
        if (eval.ThresholdValue > 0) {
            return plot.MyNearestCity < eval.ThresholdValue ? -9999 : 0;
        } else {
            return eval.Value * plot.MyNearestCity;
        }
    },
    // Linux XP2 RVA 0x2124680
    [](const CitySiteEvaluation & eval, const PlotEvaluation & plot, const GameCore::Player::Instance &) {
        if (eval.ThresholdValue > 0) {
            return plot.NewResourcesInInnerRing < eval.ThresholdValue ? -9999 : 0;
        } else {
            return eval.Value * plot.NewResourcesInInnerRing;
        }
    },
    // Linux XP2 RVA 0x2124780
    [](const CitySiteEvaluation & eval, const PlotEvaluation & plot, const GameCore::Player::Instance &) {
        unsigned total = 0;
        for (const auto & yield : Definitions::GetYieldDefinitions()) {
            const int index = yield->GetCollectionIndex();
            if (!eval.YieldValues[index]) continue;
            total += unsigned(eval.YieldValues[index]) * plot.InnerRingYield[index];
        }
        return static_cast<int>(total);
    },
    // Linux XP2 RVA 0x2124900
    [](const CitySiteEvaluation & eval, const PlotEvaluation & plot, const GameCore::Player::Instance &) {
        unsigned total = 0;
        for (const auto & yield : Definitions::GetYieldDefinitions()) {
            const int index = yield->GetCollectionIndex();
            if (!eval.YieldValues[index]) continue;
            total += unsigned(eval.YieldValues[index]) * plot.FullCityYield[index];
        }
        return static_cast<int>(total);
    },
    // Linux XP2 RVA 0x2124a80
    [](const CitySiteEvaluation & eval, const PlotEvaluation & plot, const GameCore::Player::Instance &) {
        if (eval.ThresholdValue > 0) return plot.IsCoastal ? 0 : -9999;
        return plot.IsCoastal && !plot.HasFreshWater ? eval.Value : 0;
    },
    // Linux XP2 RVA 0x2124b80
    [](const CitySiteEvaluation & eval, const PlotEvaluation & plot, const GameCore::Player::Instance &) {
        if (eval.ThresholdValue > 0) return plot.HasFreshWater ? 0 : -9999;
        return plot.HasFreshWater ? eval.Value : 0;
    },
    // Linux XP2 RVA 0x2124c70
    [](const CitySiteEvaluation & eval, const PlotEvaluation & plot, const GameCore::Player::Instance &) {
        unsigned total = 0;
        for (const auto & resource : Definitions::GetResourceDefinitions()) {
            const int index = resource->GetCollectionIndex();
            if (!eval.ResourceValues[index]) continue;
            total += unsigned(eval.ResourceValues[index]) * plot.NumResources[index];
        }
        return static_cast<int>(total);
    },
    // Linux XP2 RVA 0x2124df0
    [](const CitySiteEvaluation & eval, const PlotEvaluation & plot, const GameCore::Player::Instance &) {
        unsigned total = 0;
        for (const auto & feature : Definitions::GetFeatureDefinitions()) {
            const int index = feature->GetCollectionIndex();
            if (!eval.FeatureValues[index]) continue;
            total += unsigned(eval.FeatureValues[index]) * plot.NumFeatures[index];
        }
        return static_cast<int>(total);
    },
    // Linux XP2 RVA 0x2124f70
    [](const CitySiteEvaluation & eval, const PlotEvaluation & plot, const GameCore::Player::Instance &) {
        const uint bonus = Utilities::MakeHash("RESOURCECLASS_BONUS");
        const uint luxury = Utilities::MakeHash("RESOURCECLASS_LUXURY");
        const uint strategic = Utilities::MakeHash("RESOURCECLASS_STRATEGIC");
        unsigned total = 0;
        for (const auto & resource : Definitions::GetResourceDefinitions()) {
            const int index = resource->GetCollectionIndex();
            if (plot.NumResources[index] <= 0) continue;
            const uint resourceClass = Utilities::MakeHash(resource->GetResourceClassType());
            if (resourceClass == bonus) {
                total += unsigned(eval.ResourceClassValues[0]) * plot.NumResources[index];
            } else if (resourceClass == luxury) {
                total += unsigned(eval.ResourceClassValues[1]) * plot.NumResources[index];
            } else if (resourceClass == strategic) {
                total += unsigned(eval.ResourceClassValues[2]) * plot.NumResources[index];
            }
        }
        return static_cast<int>(total);
    },
    // Linux XP2 RVA 0x2125190
    [](const CitySiteEvaluation & eval, const PlotEvaluation & plot, const GameCore::Player::Instance & player) {
        int total = 0;
        if (eval.ThresholdValue > 0 && plot.Continent != ContinentTypes{-1} &&
            !player.GetCities().HasCityOnContinent(plot.Continent))
            total = eval.ThresholdValue;
        if (plot.Continent != ContinentTypes{-1} &&
            player.GetCities().GetHomeContinent() != ContinentTypes{-1} &&
            player.GetCities().GetHomeContinent() != plot.Continent)
            total += eval.Value;
        return total;
    },
    // Linux XP2 RVA 0x21252e0
    [](const CitySiteEvaluation & eval, const PlotEvaluation & plot, const GameCore::Player::Instance &) {
        if (eval.ThresholdValue < 0) {
            return plot.CulturalPressure <= eval.ThresholdValue ? -9999 : 0;
        } else {
            return eval.Value * plot.CulturalPressure;
        }
    }
}};
}

// Linux XP2 RVA 0x211f6e0
GameAttribute CityPlanner::ScorePlot(
    const GameCore::AI::PlotEvaluation & plotEval,
    GameCore::AI::SettleScoreInformation * info) const {
    GameAttribute score(false, GameCore::FixedPoint{0}, GameCore::FixedPoint{0});
    score.Base().SetMinValue(GameCore::FixedPoint{0});
    const auto & plotEvalDefs = Definitions::GetPlotEvalConditionDefinitions();

    if (plotEval.IsValid) {
        int def = 0;
        auto curEvaluator = SiteEvaluators::evalFunctions.data();
        for (const auto & eval : m_settlePreferences) {
            if (!eval.ThresholdValue && !eval.Value) {
                ++curEvaluator;
                ++def;
                continue;
            }

            const auto * const & curDef = plotEvalDefs.At(static_cast<unsigned int>(def));
            const GameCore::FixedPoint curScore = (*curEvaluator)(eval, plotEval, *m_player);
            if (curScore == GameCore::FixedPoint{-9999}) {
                if (!m_player->IsHuman()) {
                    score.Modifier().AddStep(GameCore::FixedPoint{-100},
                        curDef->GetPoorTooltipString());
                    break;
                }
            } else {
                if (info) {
                    if (curScore <= GameCore::FixedPoint{curDef->GetPoorValue()} &&
                        curDef->GetPoorTooltipString()) {
                        info->IsGoodReason.push_back(false);
                        info->Title.push_back(eval.TooltipString);
                        info->Explanation.push_back(::String::Basic(curDef->GetPoorTooltipString()));
                    } else if (curScore >= GameCore::FixedPoint{curDef->GetGoodValue()} &&
                        curDef->GetGoodTooltipString()) {
                        info->IsGoodReason.push_back(true);
                        info->Title.push_back(eval.TooltipString);
                        info->Explanation.push_back(::String::Basic(curDef->GetGoodTooltipString()));
                    }
                }

                score.Base().AddStep(curScore, eval.TooltipString.c_str());
            }

            ++curEvaluator;
            ++def;
        }

        score.Base().AddStep(
            GameCore::FixedPoint{int(0u - plotEval.Danger)},
            "LOC_SETTLEMENT_RECOMMENDATION_DANGER");
    }

    if (info) {
        info->PlotIndex = GameCore::Map::GetInstance().GetPlotIndex(plotEval.Location);
        info->Score = score.Value();
    }
    return score;
}

// Linux XP2 RVA 0x2127bc0
void CityPlanner::SetBaseExpansionScore(int baseScore) {
    m_expansionScore = std::min(baseScore, m_expansionScore);
}

// Linux XP2 RVA 0x211fdf0
void CityPlanner::ResetExpansionScore(int baseScore, int perCity) {
    m_expansionScore = m_player->GetCities().GetCount() * perCity + baseScore;
    m_turnsSinceCityFounding = 0;
}

// Linux XP2 RVA 0x2127d70
void CityPlanner::ChangeExpansionScore(int delta) {
    m_expansionScore = static_cast<int>(unsigned(m_expansionScore) + unsigned(delta));
}

} // namespace GameCore::AI

// Linux XP2 RVA 0x21135a0
GameCore::AI::CityPlanner::CityEvaluation & GameCore::AI::CityPlanner::GetSettlePreferences() { return m_settlePreferences; }

namespace GameCore::AI {

// Linux XP2 RVA 0x211ef30
void CityPlanner::AddPlayerAgenda(GameCore::AgendaTypes agenda) {
    auto& wondersHandler = Context::Globals::GetGame()->GetGlobalAi().GetWondersHandler();
    auto& districtsHandler = Context::Globals::GetGame()->GetGlobalAi().GetDistrictsHandler();
    auto& citySpecializationHandler = Context::Globals::GetGame()->GetGlobalAi().GetCitySpecializationHandler();
    auto& citySiteHandler = Context::Globals::GetGame()->GetGlobalAi().GetCitySiteHandler();
    wondersHandler.ExecuteAgendaQuery(m_wonderPreferences, agenda, m_player->GetHandicap());
    districtsHandler.ExecuteAgendaQuery(m_districtPreferences, agenda, m_player->GetHandicap());
    citySpecializationHandler.ExecuteAgendaQuery(m_defaultCitySpecializationOffsets, agenda, m_player->GetHandicap());
    citySiteHandler.ExecuteAgendaQuery(m_settlePreferences, agenda, m_player->GetHandicap());
}

} // namespace GameCore::AI
