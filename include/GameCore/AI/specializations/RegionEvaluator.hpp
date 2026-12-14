#pragma once

#include "xp2/types.hpp"
#include "GameCore/AI/region_evaluator.hpp"

namespace GameCore::AI {

// Native base: public Platform::Job
template<> class RegionEvaluator<xp2::Type<"GameCore::AI::CitySettleSiteEvaluation, GameCore::AI::PlotEvaluation">> {
public:
    // XP2 declaration 0x21279e0
    void Reset();
    // XP2 declaration 0x2127af0
    // DWARF: void Initialize(GameCore::PlayerTypes player, GameCore::IDType region, GameCore::AI::RegionEvaluator<GameCore::AI::CitySettleSiteEvaluation, GameCore::AI::PlotEvaluation>::EvalFcn evaluator, GameCore::AI::RegionEvaluator<GameCore::AI::CitySettleSiteEvaluation, GameCore::AI::PlotEvaluation>::InitFcn initializor);
    void Initialize(GameCore::PlayerTypes player, GameCore::IDType region, xp2::Type<"GameCore::AI::RegionEvaluator<GameCore::AI::CitySettleSiteEvaluation, GameCore::AI::PlotEvaluation>::EvalFcn"> evaluator, xp2::Type<"GameCore::AI::RegionEvaluator<GameCore::AI::CitySettleSiteEvaluation, GameCore::AI::PlotEvaluation>::InitFcn"> initializor);
    // XP2 declaration 0x2127ce0
    GameCore::IDType GetRegion() const;
    // XP2 declaration 0x2127cf0
    // DWARF: GameCore::AI::RegionEvaluator<GameCore::AI::CitySettleSiteEvaluation, GameCore::AI::PlotEvaluation>::const_iterator begin() const;
    xp2::Type<"GameCore::AI::RegionEvaluator<GameCore::AI::CitySettleSiteEvaluation, GameCore::AI::PlotEvaluation>::const_iterator"> begin() const;
    // XP2 declaration 0x2127d00
    // DWARF: GameCore::AI::RegionEvaluator<GameCore::AI::CitySettleSiteEvaluation, GameCore::AI::PlotEvaluation>::const_iterator end() const;
    xp2::Type<"GameCore::AI::RegionEvaluator<GameCore::AI::CitySettleSiteEvaluation, GameCore::AI::PlotEvaluation>::const_iterator"> end() const;
    // XP2 declaration 0x2127ee0
    bool IsReady() const;
    // XP2 declaration 0x2127ef0
    bool HasLocation() const;
    // XP2 declaration 0x2128950
    // DWARF: void InitializeFromLoad(GameCore::AI::RegionEvaluator<GameCore::AI::CitySettleSiteEvaluation, GameCore::AI::PlotEvaluation>::EvalFcn evaluator);
    void InitializeFromLoad(xp2::Type<"GameCore::AI::RegionEvaluator<GameCore::AI::CitySettleSiteEvaluation, GameCore::AI::PlotEvaluation>::EvalFcn"> evaluator);
    // XP2 declaration 0x212bc90
    void Read(Serialization::IStream & stream);
    // XP2 declaration 0x212c1f0
    void Write(Serialization::OStream & stream) const;
    // XP2 declaration 0x212c4f0
    // DWARF: AutoVariableString toString() const;
    xp2::Type<"AutoVariableString"> toString() const;
    // XP2 declaration 0x212c8d0
    // DWARF: RegionEvaluator(GameCore::AI::RegionEvaluator<GameCore::AI::CitySettleSiteEvaluation, GameCore::AI::PlotEvaluation> &&);
    RegionEvaluator(RegionEvaluator<xp2::Type<"GameCore::AI::CitySettleSiteEvaluation, GameCore::AI::PlotEvaluation">> &&);
    // XP2 declaration 0x212cbf0
    // XP2 declaration 0x212cc30
    virtual ~RegionEvaluator();
    // XP2 declaration 0x212cc50
    virtual void Execute(const uint32_t nThreadID);
protected:
    // XP2 declaration 0x212d0a0
    GameCore::AI::PlotEvaluation & Scratchpad();
public:
    // XP2 declaration 0x2131b70
    RegionEvaluator();
    // XP2 declaration 0x2134390
    // DWARF: RegionEvaluator(const GameCore::AI::RegionEvaluator<GameCore::AI::CitySettleSiteEvaluation, GameCore::AI::PlotEvaluation> &);
    RegionEvaluator(const RegionEvaluator<xp2::Type<"GameCore::AI::CitySettleSiteEvaluation, GameCore::AI::PlotEvaluation">> &);
private:
    GameCore::PlayerTypes m_playerId;  // 0x28
    GameCore::IDType m_regionId;  // 0x2c
    xp2::Type<"GameCore::AI::RegionEvaluator<GameCore::AI::CitySettleSiteEvaluation, GameCore::AI::PlotEvaluation>::EvalVector"> m_evaluations;  // 0x30
    xp2::Type<"GameCore::AI::RegionEvaluator<GameCore::AI::CitySettleSiteEvaluation, GameCore::AI::PlotEvaluation>::EvalFcn"> m_evaluator;  // 0x50
    xp2::Type<"GameCore::AI::PlotEvaluation"> m_intermediateData;  // 0x80
    bool m_hasPositiveEval;  // 0x158
    bool m_hasCompleted;  // 0x159
};

// Native base: public Platform::Job
template<> class RegionEvaluator<xp2::Type<"GameCore::Barbarian::CampLocationEvaluation, int">> {
public:
    // XP2 declaration 0x2832ad0
    // DWARF: void Initialize(GameCore::PlayerTypes player, GameCore::IDType region, GameCore::AI::RegionEvaluator<GameCore::Barbarian::CampLocationEvaluation, int>::EvalFcn evaluator, GameCore::AI::RegionEvaluator<GameCore::Barbarian::CampLocationEvaluation, int>::InitFcn initializor);
    void Initialize(GameCore::PlayerTypes player, GameCore::IDType region, xp2::Type<"GameCore::AI::RegionEvaluator<GameCore::Barbarian::CampLocationEvaluation, int>::EvalFcn"> evaluator, xp2::Type<"GameCore::AI::RegionEvaluator<GameCore::Barbarian::CampLocationEvaluation, int>::InitFcn"> initializor);
    // XP2 declaration 0x2832db0
    bool HasLocation() const;
    // XP2 declaration 0x2832dc0
    const GameCore::Barbarian::CampLocationEvaluation & back() const;
    // XP2 declaration 0x2832df0
    GameCore::Barbarian::CampLocationEvaluation & back();
    // XP2 declaration 0x2832e00
    // DWARF: GameCore::AI::RegionEvaluator<GameCore::Barbarian::CampLocationEvaluation, int>::iterator end();
    xp2::Type<"GameCore::AI::RegionEvaluator<GameCore::Barbarian::CampLocationEvaluation, int>::iterator"> end();
    // XP2 declaration 0x2832e10
    // DWARF: GameCore::AI::RegionEvaluator<GameCore::Barbarian::CampLocationEvaluation, int>::iterator begin();
    xp2::Type<"GameCore::AI::RegionEvaluator<GameCore::Barbarian::CampLocationEvaluation, int>::iterator"> begin();
    // XP2 declaration 0x283c600
    // DWARF: RegionEvaluator(GameCore::AI::RegionEvaluator<GameCore::Barbarian::CampLocationEvaluation, int> &&);
    RegionEvaluator(RegionEvaluator<xp2::Type<"GameCore::Barbarian::CampLocationEvaluation, int">> &&);
    // XP2 declaration 0x283c730
    // XP2 declaration 0x283c760
    virtual ~RegionEvaluator();
protected:
    // XP2 declaration 0x283ce30
    int & Scratchpad();
public:
    // XP2 declaration 0x283dc10
    RegionEvaluator();
private:
    GameCore::PlayerTypes m_playerId;  // 0x28
    GameCore::IDType m_regionId;  // 0x2c
    xp2::Type<"GameCore::AI::RegionEvaluator<GameCore::Barbarian::CampLocationEvaluation, int>::EvalVector"> m_evaluations;  // 0x30
    xp2::Type<"GameCore::AI::RegionEvaluator<GameCore::Barbarian::CampLocationEvaluation, int>::EvalFcn"> m_evaluator;  // 0x50
    int m_intermediateData;  // 0x80
    bool m_hasPositiveEval;  // 0x84
    bool m_hasCompleted;  // 0x85
};

} // namespace GameCore::AI
