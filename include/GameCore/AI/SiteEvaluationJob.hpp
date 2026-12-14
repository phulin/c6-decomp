#pragma once

#include "AutoVariableString.hpp"
#include "XP2/Types.hpp"
#include "Types/Vector.hpp"
#include "GameCore/AI/CitySettleSiteEvaluation.hpp"

namespace GameCore::AI {

// Native base: public Platform::Job
class SiteEvaluationJob {
    using EvalVector = ::Types::Vector<CitySettleSiteEvaluation, ::Types::LinearAlloc::Default<1, 0>>;
public:
    // XP2 declaration 0x2133c50
    SiteEvaluationJob(const GameCore::AI::SiteEvaluationJob &);
    // XP2 declaration 0x21922f0
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
    // XP2 declaration 0x2192860
    SiteEvaluationJob();
    // XP2 declaration 0x21928d0
    // XP2 declaration 0x2192930
    virtual ~SiteEvaluationJob();
    // XP2 declaration 0x2192900
    void Reset();
    // XP2 declaration 0x2192950
    void ResetTurn();
    // XP2 declaration 0x2192960
    void Initialize(GameCore::PlayerTypes owner, GameCore::IDType regionId);
    // XP2 declaration 0x2192b10
    virtual void Execute(const uint32_t threadId);
private:
    // XP2 declaration 0x2192d40
    bool EvaluatePlot(const GameCore::Map::Plot::Instance * plot, GameCore::AI::PlotEvaluation & eval) const;
    // XP2 declaration 0x2193240
    bool CanFoundCity(const GameCore::Map::Plot::Instance * plot) const;
    // XP2 declaration 0x2193280
    int CalculatePotentialYield(const GameCore::Map::Plot::Instance * plot, GameCore::YieldTypes yield) const;
    // XP2 declaration 0x21932b0
    int GetBestImprovementFor(GameCore::YieldTypes yield, const GameCore::PlotCoord & coord, GameCore::TerrainTypes terrain, GameCore::FeatureTypes feature, GameCore::ResourceTypes resource) const;
public:
    // XP2 declaration 0x21933d0
    void Log() const;
private:
    GameCore::PlayerTypes m_playerId;  // 0x28
    int m_scanSize;  // 0x2c
    GameCore::IDType m_regionId;  // 0x30
    GameCore::PlotCoord m_settleSpot;  // 0x34
    EvalVector m_results;  // 0x40
    bool m_hasGoodSpot;  // 0x58
    bool m_completed;  // 0x59
    const GameCore::AI::CityPlanner * m_planner;  // 0x60
};

} // namespace GameCore::AI
