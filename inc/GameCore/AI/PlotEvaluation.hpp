#pragma once

#include "Libraries.hpp"

class AutoVariableString;
namespace GameCore::Definition { class Terrain; }
namespace GameCore::Definition { class Yield; }

#include "FixedPointT.hpp"
#include "GameCore/ContinentTypes.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"
#include "GameCore/Definitions/GetTerrainDefinitions.hpp"
#include "GameCore/Definitions/GetYieldDefinitions.hpp"
#include "GameCore/FixedPoint.hpp"
#include "GameCore/IndexList.hpp"
#include "GameCore/PlotCoord.hpp"
#include "Types/LinearAlloc/Default.hpp"
#include "Types/Vector.hpp"

namespace GameCore::AI {

struct PlotEvaluation {
    GameCore::PlotCoord Location;
    GameCore::ContinentTypes Continent;
    GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void> InnerRingYield;
    GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void> FullCityYield;
    GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>, &GameCore::Definitions::GetTerrainDefinitions, void> NumTerrains;
    int MyNearestCity;
    int NearestEnemyCity;
    int Danger;
    int CulturalPressure;
    bool IsCoastal;
    bool HasFreshWater;
    bool IsValid;
    int NewResourcesInInnerRing;
    ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > NumResourcesInnerRing;
    ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > NumResources;
    ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > NumFeatures;
    GameCore::FixedPoint PlotScore;
    // XP2 declaration 0x2192370
    void Initialize();
    // XP2 declaration 0x2192400
    void Reset();
    // XP2 declaration 0x21920b0
    AutoVariableString toString() const;
    PlotEvaluation() = default;
    PlotEvaluation(const PlotEvaluation&) = default;
    PlotEvaluation(PlotEvaluation&&) = default;
    PlotEvaluation& operator=(const PlotEvaluation&) = default;
    PlotEvaluation& operator=(PlotEvaluation&&);
};

} // namespace GameCore::AI

namespace GameCore::AI {

// Linux XP2 RVA 0x2195260
[[gnu::used]] inline PlotEvaluation& PlotEvaluation::operator=(PlotEvaluation&&) = default;

} // namespace GameCore::AI
