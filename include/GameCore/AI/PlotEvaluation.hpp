#pragma once

#include "AutoVariableString.hpp"
#include "XP2/Types.hpp"
#include "GameCore/DefinitionIndexLists.hpp"
#include "GameCore/YieldIndexList.hpp"
#include <vector>

namespace Serialization {
OStream& operator<<(OStream&, const GameCore::AI::PlotEvaluation&);
IStream& operator>>(IStream&, GameCore::AI::PlotEvaluation&);
} // namespace Serialization

namespace GameCore::AI {

class PlotEvaluation {
    friend Serialization::OStream& Serialization::operator<<(Serialization::OStream&, const PlotEvaluation&);
    friend Serialization::IStream& Serialization::operator>>(Serialization::IStream&, PlotEvaluation&);
public:
    PlotEvaluation();
    ~PlotEvaluation();
    PlotEvaluation(GameCore::AI::PlotEvaluation &&);
    PlotEvaluation(const GameCore::AI::PlotEvaluation &);
    // XP2 declaration 0x21920b0
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
    void Initialize();
    void Reset();
    GameCore::AI::PlotEvaluation & operator=(GameCore::AI::PlotEvaluation &&);
private:
    friend class CityPlanner;
    friend struct StrategicLifetimeTest;
    GameCore::PlotCoord Location;  // 0x0
    GameCore::ContinentTypes Continent{-1};  // 0x8
    GameCore::YieldIndexList<int> InnerRingYield;  // 0x10
    GameCore::YieldIndexList<int> FullCityYield;  // 0x30
    GameCore::TerrainIndexList<int> NumTerrains;  // 0x50
    int MyNearestCity;  // 0x70
    int NearestEnemyCity;  // 0x74
    int Danger;  // 0x78
    int CulturalPressure;  // 0x7c
    bool IsCoastal;  // 0x80
    bool HasFreshWater;  // 0x81
    bool IsValid;  // 0x82
    int NewResourcesInInnerRing;  // 0x84
    std::vector<int> NumResourcesInnerRing;  // 0x88
    std::vector<int> NumResources;  // 0xa0
    std::vector<int> NumFeatures;  // 0xb8
    GameCore::FixedPoint PlotScore;  // 0xd0
};

} // namespace GameCore::AI
