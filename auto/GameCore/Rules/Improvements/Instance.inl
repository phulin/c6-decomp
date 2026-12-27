#pragma once
#include "GameCore/Rules/Improvements/Instance.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/Improvement/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Player/Improvements.hpp"
#include "GameCore/Rules/Economic/Instance.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/GameSummary/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Rules/Districts/Instance.hpp"
#include "GameCore/Rules/Placement/Instance.hpp"
#include "GameCore/Rules/Units/Instance.hpp"
#include "GameCore/Rules/Yields/Instance.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/XP2/Context/Instance.hpp"
#include "GameCore/XP2/Game/Instance.hpp"
#include "GameCore/XP2/Map/Instance.hpp"
#include "GameCore/Game/Instance.inl"
#include "GameCore/Map/Player/Visibility/Instance.inl"
#include "GameCore/Unit/Instance.inl"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/PlotCoord.hpp"
inline void GameCore::Rules::Improvements::Instance::HandleImprovementVisResets(GameCore::PlayerTypes) {}
inline void GameCore::Rules::Improvements::Instance::UnitMoved(
    GameCore::Unit::Instance * pkUnit, GameCore::PlotCoord kPreviousLocation) {
    const GameCore::Map::Plot::Instance * pkPlot = pkUnit->GetPlot();
    UnitActivateImprovement(pkUnit, pkPlot);
    UnitTakeMovementDamage(pkUnit, kPreviousLocation);
}
