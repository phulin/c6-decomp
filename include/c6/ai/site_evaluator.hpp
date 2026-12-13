#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::CitySiteEvaluation
namespace GameCore::AI {
struct CitySiteEvaluation {
public:
    // XP2 declaration 0x2103770
    ~CitySiteEvaluation();
    // XP2 declaration 0x2112ee0
    GameCore::AI::CitySiteEvaluation & operator=(const GameCore::AI::CitySiteEvaluation &);
    // XP2 declaration 0x2129e00
    CitySiteEvaluation(GameCore::AI::CitySiteEvaluation &&);
    // XP2 declaration 0x212a010
    CitySiteEvaluation(const GameCore::AI::CitySiteEvaluation &);
    GameCore::AI::CitySiteConditions Condition;  // offset 0x0
    int ThresholdValue;  // offset 0x4
    int Value;  // offset 0x8
    Types::Vector<int, Types::LinearAlloc::Default<1, 0> > YieldValues;  // offset 0x10
    Types::Vector<int, Types::LinearAlloc::Default<1, 0> > ResourceValues;  // offset 0x28
    Types::Vector<int, Types::LinearAlloc::Default<1, 0> > FeatureValues;  // offset 0x40
    Types::Vector<int, Types::LinearAlloc::Default<1, 0> > ResourceClassValues;  // offset 0x58
    String::Basic TooltipString;  // offset 0x70
    // XP2 declaration 0x2192520
    CitySiteEvaluation();
    // XP2 declaration 0x21131d0
    void Initialize(int i);
    // XP2 declaration 0x2192660
    void AddSubValue(int value, const String::Basic & subType);
    // XP2 declaration 0x2191fa0
    AutoVariableString toString() const;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::PlotEvaluation
namespace GameCore::AI {
struct PlotEvaluation {
public:
    // XP2 declaration 0x2128110
    PlotEvaluation();
    // XP2 declaration 0x21282f0
    ~PlotEvaluation();
    // XP2 declaration 0x212ca90
    PlotEvaluation(GameCore::AI::PlotEvaluation &&);
    // XP2 declaration 0x2133f70
    PlotEvaluation(const GameCore::AI::PlotEvaluation &);
    // XP2 declaration 0x2195260
    GameCore::AI::PlotEvaluation & operator=(GameCore::AI::PlotEvaluation &&);
    // XP2 declaration 0x2192370
    void Initialize();
    // XP2 declaration 0x2192400
    void Reset();
    GameCore::PlotCoord Location;  // offset 0x0
    GameCore::ContinentTypes Continent;  // offset 0x8
    GameCore::YieldIndexList<int> InnerRingYield;  // offset 0x10
    GameCore::YieldIndexList<int> FullCityYield;  // offset 0x30
    GameCore::TerrainIndexList<int> NumTerrains;  // offset 0x50
    int MyNearestCity;  // offset 0x70
    int NearestEnemyCity;  // offset 0x74
    int Danger;  // offset 0x78
    int CulturalPressure;  // offset 0x7c
    bool IsCoastal;  // offset 0x80
    bool HasFreshWater;  // offset 0x81
    bool IsValid;  // offset 0x82
    int NewResourcesInInnerRing;  // offset 0x84
    Types::Vector<int, Types::LinearAlloc::Default<1, 0> > NumResourcesInnerRing;  // offset 0x88
    Types::Vector<int, Types::LinearAlloc::Default<1, 0> > NumResources;  // offset 0xa0
    Types::Vector<int, Types::LinearAlloc::Default<1, 0> > NumFeatures;  // offset 0xb8
    GameCore::FixedPoint PlotScore;  // offset 0xd0
    // XP2 declaration 0x21920b0
    AutoVariableString toString() const;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::RegionEvaluator<GameCore::AI::CitySettleSiteEvaluation, GameCore::AI::PlotEvaluation>
namespace GameCore::AI {
class RegionEvaluator<GameCore::AI::CitySettleSiteEvaluation, GameCore::AI::PlotEvaluation> : public Platform::Job {
private:
    /* template argument T = GameCore::AI::CitySettleSiteEvaluation */
    /* template argument U = GameCore::AI::PlotEvaluation */
public:
    // XP2 declaration 0x212c8d0
    RegionEvaluator(GameCore::AI::RegionEvaluator<GameCore::AI::CitySettleSiteEvaluation, GameCore::AI::PlotEvaluation> &&);
    // XP2 declaration 0x212cbf0
    // XP2 declaration 0x212cc30
    virtual ~RegionEvaluator();  // virtual slot 0
    // XP2 declaration 0x2134390
    RegionEvaluator(const GameCore::AI::RegionEvaluator<GameCore::AI::CitySettleSiteEvaluation, GameCore::AI::PlotEvaluation> &);
    // XP2 declaration 0x2131b70
    RegionEvaluator();
private:
    using EvalVector = Types::Vector<GameCore::AI::CitySettleSiteEvaluation, Types::LinearAlloc::Default<1, 0> >;
    using iterator = Types::Vector<GameCore::AI::CitySettleSiteEvaluation, Types::LinearAlloc::Default<1, 0> >::iterator;
    using const_iterator = Types::Vector<GameCore::AI::CitySettleSiteEvaluation, Types::LinearAlloc::Default<1, 0> >::const_iterator;
    using InitFcn = std::__1::function<void (GameCore::AI::PlotEvaluation &)>;
    using EvalFcn = std::__1::function<bool (const GameCore::Map::Plot::Instance *, GameCore::AI::CitySettleSiteEvaluation &, GameCore::AI::PlotEvaluation &)>;
public:
    // XP2 declaration 0x2127af0
    void Initialize(GameCore::PlayerTypes player, GameCore::IDType region, GameCore::AI::RegionEvaluator<GameCore::AI::CitySettleSiteEvaluation, GameCore::AI::PlotEvaluation>::EvalFcn evaluator, GameCore::AI::RegionEvaluator<GameCore::AI::CitySettleSiteEvaluation, GameCore::AI::PlotEvaluation>::InitFcn initializor);
    // XP2 declaration 0x2128950
    void InitializeFromLoad(GameCore::AI::RegionEvaluator<GameCore::AI::CitySettleSiteEvaluation, GameCore::AI::PlotEvaluation>::EvalFcn evaluator);
    // XP2 declaration 0x21279e0
    void Reset();
    // XP2 declaration 0x212cc50
    virtual void Execute(const uint32 nThreadID);  // virtual slot 2
    // XP2 declaration 0x2127ce0
    GameCore::IDType GetRegion() const;
    // XP2 declaration 0x2127ee0
    bool IsReady() const;
    // XP2 declaration 0x2127ef0
    bool HasLocation() const;
    // No separate body
    GameCore::AI::RegionEvaluator<GameCore::AI::CitySettleSiteEvaluation, GameCore::AI::PlotEvaluation>::iterator begin();
    // XP2 declaration 0x2127cf0
    GameCore::AI::RegionEvaluator<GameCore::AI::CitySettleSiteEvaluation, GameCore::AI::PlotEvaluation>::const_iterator begin() const;
    // No separate body
    GameCore::AI::RegionEvaluator<GameCore::AI::CitySettleSiteEvaluation, GameCore::AI::PlotEvaluation>::iterator end();
    // XP2 declaration 0x2127d00
    GameCore::AI::RegionEvaluator<GameCore::AI::CitySettleSiteEvaluation, GameCore::AI::PlotEvaluation>::const_iterator end() const;
    // No separate body
    GameCore::AI::CitySettleSiteEvaluation & back();
    // No separate body
    const GameCore::AI::CitySettleSiteEvaluation & back() const;
    // XP2 declaration 0x212bc90
    void Read(Serialization::IStream & stream);
    // XP2 declaration 0x212c1f0
    void Write(Serialization::OStream & stream) const;
    // XP2 declaration 0x212c4f0
    AutoVariableString toString() const;
protected:
    // XP2 declaration 0x212d0a0
    GameCore::AI::PlotEvaluation & Scratchpad();
private:
    GameCore::PlayerTypes m_playerId;  // offset 0x28
    GameCore::IDType m_regionId;  // offset 0x2c
    GameCore::AI::RegionEvaluator<GameCore::AI::CitySettleSiteEvaluation, GameCore::AI::PlotEvaluation>::EvalVector m_evaluations;  // offset 0x30
    GameCore::AI::RegionEvaluator<GameCore::AI::CitySettleSiteEvaluation, GameCore::AI::PlotEvaluation>::EvalFcn m_evaluator;  // offset 0x50
    GameCore::AI::PlotEvaluation m_intermediateData;  // offset 0x80
    bool m_hasPositiveEval;  // offset 0x158
    bool m_hasCompleted;  // offset 0x159
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::SiteEvaluationJob
namespace GameCore::AI {
class SiteEvaluationJob : public Platform::Job {
public:
    // XP2 declaration 0x2133c50
    SiteEvaluationJob(const GameCore::AI::SiteEvaluationJob &);
    // XP2 declaration 0x2192860
    SiteEvaluationJob();
    // XP2 declaration 0x21928d0
    // XP2 declaration 0x2192930
    virtual ~SiteEvaluationJob();  // virtual slot 0
    // XP2 declaration 0x2192900
    void Reset();
    // XP2 declaration 0x2192950
    void ResetTurn();
    // XP2 declaration 0x2192960
    void Initialize(GameCore::PlayerTypes owner, GameCore::IDType regionId);
    // XP2 declaration 0x2192b10
    virtual void Execute(const uint32 threadId);  // virtual slot 2
    // No separate body
    void MarkComplete();
    // No separate body
    bool IsReady() const;
    // No separate body
    bool HasSettleLocation() const;
    // No separate body
    GameCore::FixedPoint GetBestScore() const;
    // No separate body
    GameCore::PlotCoord GetBestLocation() const;
    // No separate body
    GameCore::IDType GetRegion() const;
    // XP2 declaration 0x21933d0
    void Log() const;
    // XP2 declaration 0x21922f0
    AutoVariableString toString() const;
private:
    using EvalVector = Types::Vector<GameCore::AI::PlotEvaluation, Types::LinearAlloc::Default<1, 0> >;
    using iterator = Types::Vector<GameCore::AI::PlotEvaluation, Types::LinearAlloc::Default<1, 0> >::iterator;
    using const_iterator = Types::Vector<GameCore::AI::PlotEvaluation, Types::LinearAlloc::Default<1, 0> >::const_iterator;
public:
    // No separate body
    GameCore::AI::SiteEvaluationJob::iterator begin();
    // No separate body
    GameCore::AI::SiteEvaluationJob::const_iterator begin() const;
    // No separate body
    GameCore::AI::SiteEvaluationJob::iterator end();
    // No separate body
    GameCore::AI::SiteEvaluationJob::const_iterator end() const;
    // No separate body
    unsigned int size() const;
private:
    // XP2 declaration 0x2192d40
    bool EvaluatePlot(const GameCore::Map::Plot::Instance * plot, GameCore::AI::PlotEvaluation & eval) const;
    // XP2 declaration 0x2193240
    bool CanFoundCity(const GameCore::Map::Plot::Instance * plot) const;
    // XP2 declaration 0x21932b0
    int GetBestImprovementFor(GameCore::YieldTypes yield, const GameCore::PlotCoord & coord, GameCore::TerrainTypes terrain, GameCore::FeatureTypes feature, GameCore::ResourceTypes resource) const;
    // XP2 declaration 0x2193280
    int CalculatePotentialYield(const GameCore::Map::Plot::Instance * plot, GameCore::YieldTypes yield) const;
    GameCore::PlayerTypes m_playerId;  // offset 0x28
    int m_scanSize;  // offset 0x2c
    GameCore::IDType m_regionId;  // offset 0x30
    GameCore::PlotCoord m_settleSpot;  // offset 0x34
    GameCore::AI::SiteEvaluationJob::EvalVector m_results;  // offset 0x40
    bool m_hasGoodSpot;  // offset 0x58
    bool m_completed;  // offset 0x59
    const GameCore::AI::CityPlanner * m_planner;  // offset 0x60
};
}
#endif // XP2 scaffold
