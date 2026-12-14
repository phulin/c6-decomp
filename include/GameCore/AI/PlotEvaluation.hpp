#pragma once

#include "c6/auto_variable_string.hpp"
#include "xp2/types.hpp"

namespace GameCore::AI {

class PlotEvaluation {
public:
    // XP2 declaration 0x2128110
    PlotEvaluation();
    // XP2 declaration 0x21282f0
    ~PlotEvaluation();
    // XP2 declaration 0x212ca90
    PlotEvaluation(GameCore::AI::PlotEvaluation &&);
    // XP2 declaration 0x2133f70
    PlotEvaluation(const GameCore::AI::PlotEvaluation &);
    // XP2 declaration 0x21920b0
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
    // XP2 declaration 0x2192370
    void Initialize();
    // XP2 declaration 0x2192400
    void Reset();
    // XP2 declaration 0x2195260
    GameCore::AI::PlotEvaluation & operator=(GameCore::AI::PlotEvaluation &&);
private:
    GameCore::PlotCoord Location;  // 0x0
    GameCore::ContinentTypes Continent;  // 0x8
    xp2::Type<"GameCore::YieldIndexList<int>"> InnerRingYield;  // 0x10
    xp2::Type<"GameCore::YieldIndexList<int>"> FullCityYield;  // 0x30
    xp2::Type<"GameCore::TerrainIndexList<int>"> NumTerrains;  // 0x50
    int MyNearestCity;  // 0x70
    int NearestEnemyCity;  // 0x74
    int Danger;  // 0x78
    int CulturalPressure;  // 0x7c
    bool IsCoastal;  // 0x80
    bool HasFreshWater;  // 0x81
    bool IsValid;  // 0x82
    int NewResourcesInInnerRing;  // 0x84
    xp2::Type<"Types::Vector<int, Types::LinearAlloc::Default<1, 0> >"> NumResourcesInnerRing;  // 0x88
    xp2::Type<"Types::Vector<int, Types::LinearAlloc::Default<1, 0> >"> NumResources;  // 0xa0
    xp2::Type<"Types::Vector<int, Types::LinearAlloc::Default<1, 0> >"> NumFeatures;  // 0xb8
    GameCore::FixedPoint PlotScore;  // 0xd0
};

} // namespace GameCore::AI
