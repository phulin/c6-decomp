#include "Reconstruction/src/AutoVariable/ToString.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/GameAttribute.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorLifetime.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.parts/EvalFunc.hpp"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/InfluenceMap.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/AiTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Placement.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Leader.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_PlotEvalCondition.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Converter.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "au/GameCore/AI/CityPlanner.cpp.h"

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
        if (leaderType != static_cast<LeaderTypes>(-1)) {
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
    if (!plot || !visibility.IsRevealed(plot->GetLocation()) ||
        !GameCore::City::Placement::IsValidFoundLocation(playerId, plot->GetLocation())) return false;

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
                knownCity.GetOwner(), static_cast<GameCore::PromiseTypes>(0xfadf5055u), nullptr, nullptr, nullptr) &&
            map->GetPlotDistance(plot->GetLocation(), knownCity.GetLocation()) < incursionDistance)
            return false;
    }

    scratchpad.Danger = m_player->GetInfluenceMap().GetInfluence(plot->GetIndex());
    scratchpad.CulturalPressure = GameCore::City::CulturalIdentity::CalculateLoyaltyPerTurnAtPlot(
        m_player->GetID(), evaluation.Location, false).AsInt();

    GameCore::Player::Instance * const player = m_player;
    // Linux XP2 RVA 0x2124190
    auto plotCheck = [&visibility, &scratchpad, map, plot, player, playerId](
        const GameCore::Map::Plot::Instance * cell) {
        if (!visibility.IsRevealed(cell->GetLocation())) return;

        const int distance = map->GetPlotDistance(cell->GetLocation(), plot->GetLocation());
        if (static_cast<GameCore::PlayerTypes>(-1) != cell->GetOwner()) {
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
        if (distance <= 2 && feature != static_cast<GameCore::FeatureTypes>(-1))
            ++scratchpad.NumFeatures[static_cast<std::uint64_t>(feature)];

        const auto resource = player->GetResources().GetVisibleResource(cell->GetResourceType());
        if (resource == static_cast<GameCore::ResourceTypes>(-1)) return;

        const int count = cell->GetResourceCount();
        scratchpad.NumResources[static_cast<std::uint64_t>(resource)] += count;
        if (distance != 1) return;

        if (!player->GetResources().GetResourceAmount(
                resource, GameCore::ResourceOwnershipTypes::RESOURCE_OWNERSHIP_OWNED, true) &&
            !Definition::Utility::IsResourceBonus(resource))
            ++scratchpad.NewResourcesInInnerRing;
        scratchpad.NumResourcesInnerRing[static_cast<std::uint64_t>(resource)] += cell->GetResourceCount();
    };
    map->IterateNeighbors(plot, 5, plotCheck);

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
        if (eval.ThresholdValue > 0 && plot.Continent != static_cast<ContinentTypes>(-1) &&
            !player.GetCities().HasCityOnContinent(plot.Continent))
            total = eval.ThresholdValue;
        if (plot.Continent != static_cast<ContinentTypes>(-1) &&
            player.GetCities().GetHomeContinent() != static_cast<ContinentTypes>(-1) &&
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

} // namespace GameCore::AI

namespace GameCore::AI {

// Linux XP2 RVA 0x211ecc0
AutoVariableString CityPlanner::toString() const {
    AutoVariableString text;
    text.reserve(0x40);
    text.sprintf("Expansion: %d, Turns since last city: %d, Wonders: ",
        m_expansionScore, m_turnsSinceCityFounding);
    AutoVariable::toStringVec(text, m_wonderPreferences);
    text.append("Districts: ");
    AutoVariable::toStringVec(text, m_districtPreferences);
    text.append("Evaluators: ");
    text << m_settlePreferences;
    return text;
}

} // namespace GameCore::AI

// Linux XP2 RVA 0x211ec70
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::AI::CityPlanner & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
