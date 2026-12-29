#pragma once

#include "Reconstruction/inc/Libraries.hpp"

class AutoVariableString;
namespace GameCore::Definition { class Terrain; }
namespace GameCore::Definition { class Yield; }

#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Reconstruction/inc/GameCore/Definitions/GetTerrainDefinitions.hpp"
#include "Reconstruction/inc/GameCore/Definitions/GetYieldDefinitions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"

#include "CivTech/Libs/Types/Types_Vector.h"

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
 inline PlotEvaluation& PlotEvaluation::operator=(PlotEvaluation&&) = default;

} // namespace GameCore::AI

class AutoVariableString;

#include "CivTech/Libs/String/Common/String_Basic.h"

namespace GameCore::AI {

struct CitySiteEvaluation {
    GameCore::AI::CitySiteConditions Condition;
    int ThresholdValue;
    int Value;
    ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > YieldValues;
    ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > ResourceValues;
    ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > FeatureValues;
    ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > ResourceClassValues;
    ::String::Basic TooltipString;
    // XP2 declaration 0x2192520
    CitySiteEvaluation();
    // XP2 declaration 0x21131d0
    void Initialize(int i);
    // XP2 declaration 0x2192660
    void AddSubValue(int value, const ::String::Basic & subType);
    // XP2 declaration 0x2191fa0
    AutoVariableString toString() const;
};

} // namespace GameCore::AI

class AutoVariableString;
namespace GameCore::AI { class CityPlanner; }
namespace GameCore::AI { struct PlotEvaluation; }
namespace GameCore::Map::Plot { class Instance; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "Civ6/Src/GameCore/Interfaces/GameCore_IDType.h"

#include "CivTech/Libs/Platform/MultiPlatform/Platform_TBBJobManager.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

namespace GameCore::AI { class SiteEvaluationJob; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::AI::SiteEvaluationJob &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::AI::SiteEvaluationJob &);
}

namespace GameCore::AI {

class SiteEvaluationJob : public ::Platform::Job {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::AI::SiteEvaluationJob &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::AI::SiteEvaluationJob &);
    using EvalVector = ::Types::Vector<GameCore::AI::PlotEvaluation, ::Types::LinearAlloc::Default<1, 0> >;
    using iterator = ::Types::Vector<GameCore::AI::PlotEvaluation, ::Types::LinearAlloc::Default<1, 0> >::iterator;
    using const_iterator = ::Types::Vector<GameCore::AI::PlotEvaluation, ::Types::LinearAlloc::Default<1, 0> >::const_iterator;
    GameCore::PlayerTypes m_playerId;
    int m_scanSize;
    GameCore::IDType m_regionId;
    GameCore::PlotCoord m_settleSpot;
    GameCore::AI::SiteEvaluationJob::EvalVector m_results;
    bool m_hasGoodSpot;
    bool m_completed;
    const GameCore::AI::CityPlanner * m_planner;
public:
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
    virtual void Execute(const uint32 threadId);
    void MarkComplete();
    bool IsReady() const;
    bool HasSettleLocation() const;
    GameCore::FixedPoint GetBestScore() const;
    GameCore::PlotCoord GetBestLocation() const;
    GameCore::IDType GetRegion() const;
    // XP2 declaration 0x21933d0
    void Log() const;
    // XP2 declaration 0x21922f0
    AutoVariableString toString() const;
    GameCore::AI::SiteEvaluationJob::iterator begin();
    GameCore::AI::SiteEvaluationJob::const_iterator begin() const;
    GameCore::AI::SiteEvaluationJob::iterator end();
    GameCore::AI::SiteEvaluationJob::const_iterator end() const;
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
};

} // namespace GameCore::AI

class AutoVariableString;
namespace GameCore::Map::Plot { class Instance; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

namespace GameCore::AI {

template<class T, class U>
class RegionEvaluator : public ::Platform::Job {
    using EvalVector = ::Types::Vector<T, ::Types::LinearAlloc::Default<1, 0> >;
    using iterator = typename ::Types::Vector<T, ::Types::LinearAlloc::Default<1, 0> >::iterator;
    using const_iterator = typename ::Types::Vector<T, ::Types::LinearAlloc::Default<1, 0> >::const_iterator;
    using InitFcn = std::function<void (U &)>;
    using EvalFcn = std::function<bool (const GameCore::Map::Plot::Instance *, T &, U &)>;
    GameCore::PlayerTypes m_playerId;
    GameCore::IDType m_regionId;
    EvalVector m_evaluations;
    EvalFcn m_evaluator;
    U m_intermediateData;
    bool m_hasPositiveEval;
    bool m_hasCompleted;
public:
    // XP2 declaration 0x2131b70
    // XP2 declaration 0x283dc10
    RegionEvaluator();
    // XP2 declaration 0x2127af0
    // XP2 declaration 0x2832ad0
    void Initialize(GameCore::PlayerTypes player, GameCore::IDType region, EvalFcn evaluator, InitFcn initializor);
    // XP2 declaration 0x2128950
    void InitializeFromLoad(EvalFcn evaluator);
    // XP2 declaration 0x21279e0
    void Reset();
    // XP2 declaration 0x212cc50
    // XP2 declaration 0x283c780
    virtual void Execute(const uint32 nThreadID);
    // XP2 declaration 0x2127ce0
    GameCore::IDType GetRegion() const;
    // XP2 declaration 0x2127ee0
    bool IsReady() const;
    // XP2 declaration 0x2127ef0
    // XP2 declaration 0x2832db0
    bool HasLocation() const;
    // XP2 declaration 0x2832e10
    iterator begin();
    // XP2 declaration 0x2127cf0
    const_iterator begin() const;
    // XP2 declaration 0x2832e00
    iterator end();
    // XP2 declaration 0x2127d00
    const_iterator end() const;
    // XP2 declaration 0x2832df0
    T & back();
    // XP2 declaration 0x2832dc0
    const T & back() const;
    // XP2 declaration 0x212bc90
    void Read(::Serialization::IStream & stream);
    // XP2 declaration 0x212c1f0
    void Write(::Serialization::OStream & stream) const;
    // XP2 declaration 0x212c4f0
    AutoVariableString toString() const;
protected:
    // XP2 declaration 0x212d0a0
    // XP2 declaration 0x283ce30
    U & Scratchpad();
};

} // namespace GameCore::AI
