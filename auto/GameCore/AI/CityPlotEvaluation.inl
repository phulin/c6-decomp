#pragma once
#include "GameCore/AI/CityPlotEvaluation.hpp"
#include "GameCore/AI/CityPlotEvaluation.inl"
#include "GameCore/AI/CityPlotReservationInfo.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Definition/ImprovementBuild.inl"
#include "GameCore/AI/CityEvaluationJob.hpp"
#include "GameCore/PlotCoordOperations.inl"
#include "FixedPointT.inl"
#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/AI/CultureAi.hpp"
#include "GameCore/AI/GlobalAiProjectModifiers.inl"
#include "GameCore/AI/GrandStrategic.hpp"
#include "GameCore/AI/Military.hpp"
#include "GameCore/AI/Research.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/CityHexspace.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/City/BuildQueue.hpp"
#include "GameCore/City/Buildings.hpp"
#include "GameCore/City/CManager.hpp"
#include "GameCore/City/Manager.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Civic.hpp"
#include "GameCore/Definition/CivilizationLevel.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Project.hpp"
#include "GameCore/Definition/ProjectPrereq.hpp"
#include "GameCore/Definition/Project_XP2.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/Technology.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/Stats.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Districts.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Player/Resources.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Requirements/Results.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
namespace GameCore::AI {
inline CityPlotEvaluation::CityPlotEvaluation() : m_index(-1) {}
}
namespace GameCore::AI {
inline GameCore::AI::CityPlotReservationInfo & CityPlotEvaluation::GetReservation() { return *m_evaluation.Reservation; }
}
namespace GameCore::AI {
inline void CityPlotEvaluation::FindNeighbors(
    const ::Types::Vector<CityPlotEvaluation, ::Types::LinearAlloc::Default<1, 0>> & evaluators) {
    const auto * map = Context::Globals::GetMap();
    int curNeighbor = 0;
    // Linux XP2 RVA 0x1fe0e90
    auto setNeighbors = [this, &curNeighbor, &evaluators](const Map::Plot::Instance * plot) {
        CityPlotEvaluation * const self = this;
        if (plot->GetLocation() == self->m_plot) return;
        const auto * const pEvaluators = &evaluators;
        auto it = pEvaluators->begin();
        const auto end = pEvaluators->end();
        for (; it != end; ++it) {
            if (it->GetEvaluation().Location == plot->GetLocation()) break;
        }
        if (it == end) {
            self->m_evaluation.Neighbors[curNeighbor++] = -1;
        } else {
            self->m_evaluation.Neighbors[curNeighbor++] = static_cast<short>(it - evaluators.data());
        }
    };
    map->IterateNeighbors(m_evaluation.Location, 1, setNeighbors);
}
}
namespace GameCore::AI {
inline FixedPoint CityPlotEvaluation::BestNetPresentValue(
    int, ImprovementTypes & bestImprovement, bool & needsClearing) const {
    bestImprovement = static_cast<ImprovementTypes>(-1);
    needsClearing = false;
    FixedPoint presentValue = ValueManager::INVALID_PV;
    const auto * plot = Context::Globals::GetMap()->GetPlot(m_plot);
    if (m_evaluation.CanBuildImprovement) {
        const int numImprovements = Definitions::GetImprovementDefinitions().GetCount();
        for (int improvement = 0; improvement < numImprovements; ++improvement) {
            const FixedPoint netValue = m_evaluation.ImprovementPresentValue[improvement];
            if (netValue >= FixedPoint(0) && netValue > presentValue) {
                bestImprovement = static_cast<ImprovementTypes>(improvement);
                presentValue = netValue;
            }
        }
    }
    const auto & builder = Context::Globals::GetMap()->GetImprovementBuilder();
    const int improvement = static_cast<int>(bestImprovement);
    if (improvement != -1 && !builder.CanHaveImprovement(
            plot, bestImprovement, plot->GetOwner(), false))
        needsClearing = true;
    return presentValue;
}
}
