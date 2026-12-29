#pragma once
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Economic.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
namespace GameCore::AI {
inline int CityBuild::GetCityThreat() const { return static_cast<int>(m_cityThreat.get()); }
}
namespace GameCore::AI {
inline FAutoArchive & CityBuild::GetAutoArchive() { return m_syncArchive; }
}
namespace GameCore::AI {
inline const GameCore::AI::CityPlanner * CityBuild::GetCityPlanner() const {
    return m_cityPlanner;
}
}
namespace GameCore::AI {
inline bool CityBuild::IsUnderThreat() const { return static_cast<int>(m_cityThreat.get()) >= 0; }
}
namespace GameCore::AI {
inline GameCore::City::Instance * CityBuild::GetCity() { return m_pCity; }
}
namespace GameCore::AI {
inline const GameCore::City::Instance * CityBuild::GetCity() const { return m_pCity; }
}
inline GameCore::ImprovementTypes GameCore::AI::CityBuild::GetBestImprovementToMake() const { return m_bestImprovementToMake.get(); }
inline const GameCore::PlotCoord & GameCore::AI::CityBuild::GetBestPlotToBuy() const { return m_bestPlotToBuy.get(); }
inline const GameCore::AI::Trade::City & GameCore::AI::CityBuild::GetTrade() const { return m_cityTrade.get(); }
inline int GameCore::AI::CityBuild::DefendersNeeded() const { return m_defendersNeeded.get(); }
namespace GameCore::AI {
inline GameCore::FixedPoint CityBuild::GetCityBaseYield(GameCore::YieldTypes yield) const {
    return m_currentBaseYields.get()[static_cast<int>(yield)];
}
}
namespace GameCore::AI {
inline bool CityBuild::HasAnalyzedSurroundings() const {
    return m_doneOffTurn.get() && m_threadedEvaluator.IsUpdated();
}
}
namespace GameCore::AI {
inline GameCore::FixedPoint CityBuild::GetCityPseudoYield(GameCore::PseudoYieldTypes yield) const {
    return m_currentGpps.get()[static_cast<int>(yield)];
}
}
namespace GameCore::AI {
inline GameCore::FixedPoint CityBuild::GetCityYield(GameCore::YieldTypes yield) const {
    return m_currentYields.get()[static_cast<int>(yield)];
}
}
namespace GameCore::AI {
inline void CityBuild::CacheCityPseudoYield(GameCore::FixedPoint amount, GameCore::PseudoYieldTypes yield) {
    m_currentGpps.edit()[static_cast<int>(yield)] = amount;
}
}
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.parts/CityPlotEvaluation.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
inline void GameCore::AI::CityBuild::DoTurnDeactivate(GameCore::AI::Control::ControlPriority) {}
namespace GameCore::AI {
inline void CityBuild::InitializeArchive() {
    m_syncArchive.SetID(GetComponentID().GetBits());
    m_syncArchive.getHeader().SetPriority(6);
    m_syncArchive.SetDebugFullPayloadDeltaUnion(true);
}
}
namespace GameCore::AI {
inline GameCore::FixedPoint CityBuild::PresentValueOf(GameCore::ProjectTypes project) const {
    if (!m_plotEvaluations.size()) return ValueManager::INVALID_PV;
    GameCore::FixedPoint value(0);
    if (project != GameCore::ProjectTypes(-1))
        value = m_plotEvaluations[0].GetEvaluation().ProjectPresentValue[static_cast<int>(project)];
    return value;
}
}
namespace GameCore::AI {
inline bool CityBuild::IsReserved(const GameCore::PlotCoord& location) const {
    const GameCore::Map::Plot::Instance* plot = Context::Globals::GetMap()->GetPlot(location);
    if (plot && plot->GetCityAttributes().GetOwningCity().GetID() == m_pCity->GetID()) {
        for (const GameCore::AI::CityPlotEvaluation& evaluation : m_plotEvaluations) {
            if (evaluation.GetEvaluation().Location == location)
                return IsValidReservation(*evaluation.GetEvaluation().Reservation);
        }
    }
    return true;
}
}
