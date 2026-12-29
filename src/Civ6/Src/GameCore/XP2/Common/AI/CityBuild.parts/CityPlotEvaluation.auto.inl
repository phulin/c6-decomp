#pragma once
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.parts/CityPlotEvaluation.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementBuild.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/GlobalAiProjectModifiers.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Military.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Research.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/City_Utility.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CivilizationLevel.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ProjectPrereq.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project_XP2.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_Stats.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/XP2/Common/Requirement_Results.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_TeleportTo.h"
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
