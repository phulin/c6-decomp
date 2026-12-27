#pragma once
#include "GameCore/AI/CityBuild.hpp"
#include "FAutoVariableAccess.inl"
#include "FAutoArchive.hpp"
#include "GameCore/AI/CityPlanner.hpp"
#include "GameCore/Player/Instance.inl"
#include "GameCore/City/Instance.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/Game/Instance.inl"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Rules/Economic/Instance.hpp"
#include "GameCore/Unit/Instance.hpp"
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
