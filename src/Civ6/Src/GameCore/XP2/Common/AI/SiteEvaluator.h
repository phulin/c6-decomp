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

inline void CitySiteEvaluation::Initialize(int i) {
    Condition = static_cast<CitySiteConditions>(i);
}
}

#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Region_Container.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"

#include <algorithm>

namespace GameCore::AI { struct PlotEvaluation; }

namespace Serialization {

template<class T, class A>
OStream& operator<<(OStream&, const ::Types::Vector<T, A>&);
template<class T, class A>
IStream& operator>>(IStream&, ::Types::Vector<T, A>&);
OStream& operator<<(OStream&, const GameCore::PlayerTypes&);
IStream& operator>>(IStream&, GameCore::PlayerTypes&);
OStream& operator<<(OStream&, const GameCore::AI::PlotEvaluation&);
IStream& operator>>(IStream&, GameCore::AI::PlotEvaluation&);

} // namespace Serialization

template<class T, class A>
AutoVariableString& operator<<(AutoVariableString&, const ::Types::Vector<T, A>&);
AutoVariableString& operator<<(AutoVariableString&, const GameCore::AI::PlotEvaluation&);

namespace GameCore::AI {

// Linux XP2 template RegionEvaluator.RegionEvaluator
// Linux XP2 RVA 0x2131b70
// Linux XP2 RVA 0x283dc10
template<class T, class U>
RegionEvaluator<T, U>::RegionEvaluator()
    : m_playerId(PlayerTypes::NO_PLAYER), m_regionId(IDType(-1)),
      m_intermediateData(), m_hasPositiveEval(false), m_hasCompleted(false) {}

// The generated class inherits virtual destruction from Platform::Job.
// Linux XP2 template RegionEvaluator.~RegionEvaluator

// Linux XP2 template RegionEvaluator.Initialize
// Linux XP2 RVA 0x2127af0
// Linux XP2 RVA 0x2832ad0
template<class T, class U>
void RegionEvaluator<T, U>::Initialize(PlayerTypes player, IDType region,
                                       EvalFcn evaluator, InitFcn initializor) {
    m_playerId = player;
    m_regionId = region;
    m_evaluator = evaluator;
    const auto* found = Context::Globals::GetMap()->GetRegions().Get(int(region));
    if (found) {
        m_evaluations.resize(found->GetPlotCount());
        if (initializor) initializor(Scratchpad());
    }
    m_hasPositiveEval = false;
    m_hasCompleted = false;
}

// Linux XP2 template RegionEvaluator.InitializeFromLoad
// Linux XP2 RVA 0x2128950
template<class T, class U>
void RegionEvaluator<T, U>::InitializeFromLoad(EvalFcn evaluator) {
    m_evaluator = evaluator;
}

// Linux XP2 template RegionEvaluator.Reset
// Linux XP2 RVA 0x21279e0
template<class T, class U>
void RegionEvaluator<T, U>::Reset() { m_hasCompleted = false; }

// Linux XP2 RVA 0x212cc50
// Linux XP2 RVA 0x283c780
template<class T, class U>
void RegionEvaluator<T, U>::Execute(uint32) {
    m_hasPositiveEval = false;
    std::fill(m_evaluations.begin(), m_evaluations.end(), T{});
    if (m_regionId != IDType(-1) && m_evaluator) {
        unsigned next = 0;
        for (int i = 0; i < Context::Globals::GetMap()->GetPlotCount(); ++i) {
            const auto* plot = Context::Globals::GetMap()->GetPlotUnchecked(i);
            if (!plot || !plot->GetRegion() || plot->GetRegion()->GetID() != m_regionId) continue;
            if (next >= m_evaluations.size()) break;
            m_hasPositiveEval |= m_evaluator(plot, m_evaluations[next++], Scratchpad());
        }
    }
    std::stable_sort(m_evaluations.begin(), m_evaluations.end());
    m_hasCompleted = true;
}

// Linux XP2 template RegionEvaluator.GetRegion
// Linux XP2 RVA 0x2127ce0
template<class T, class U>
IDType RegionEvaluator<T, U>::GetRegion() const { return m_regionId; }

// Linux XP2 template RegionEvaluator.IsReady
// Linux XP2 RVA 0x2127ee0
template<class T, class U>
bool RegionEvaluator<T, U>::IsReady() const { return m_hasCompleted; }

// Linux XP2 template RegionEvaluator.HasLocation
// Linux XP2 RVA 0x2127ef0
// Linux XP2 RVA 0x2832db0
template<class T, class U>
bool RegionEvaluator<T, U>::HasLocation() const { return m_hasPositiveEval; }

// Linux XP2 template RegionEvaluator.Scratchpad
// Linux XP2 RVA 0x212d0a0
// Linux XP2 RVA 0x283ce30
template<class T, class U>
U& RegionEvaluator<T, U>::Scratchpad() { return m_intermediateData; }

// Linux XP2 template RegionEvaluator.begin
// Linux XP2 RVA 0x2832e10
template<class T, class U>
auto RegionEvaluator<T, U>::begin() -> iterator { return m_evaluations.begin(); }

// Linux XP2 RVA 0x2127cf0
template<class T, class U>
auto RegionEvaluator<T, U>::begin() const -> const_iterator { return m_evaluations.begin(); }

// Linux XP2 template RegionEvaluator.end
// Linux XP2 RVA 0x2832e00
template<class T, class U>
auto RegionEvaluator<T, U>::end() -> iterator { return m_evaluations.end(); }

// Linux XP2 RVA 0x2127d00
template<class T, class U>
auto RegionEvaluator<T, U>::end() const -> const_iterator { return m_evaluations.end(); }

// Linux XP2 template RegionEvaluator.back
// Linux XP2 RVA 0x2832df0
template<class T, class U>
T& RegionEvaluator<T, U>::back() { return m_evaluations.back(); }

// Linux XP2 RVA 0x2832dc0
template<class T, class U>
const T& RegionEvaluator<T, U>::back() const { return m_evaluations.back(); }

// Linux XP2 template RegionEvaluator.Read
// Linux XP2 RVA 0x212bc90
template<class T, class U>
void RegionEvaluator<T, U>::Read(Serialization::IStream& stream) {
    int version;
    stream >> version;
    stream >> m_playerId;
    stream >> m_regionId;
    stream >> m_evaluations;
    stream >> m_intermediateData;
    stream >> m_hasPositiveEval;
}

// Linux XP2 template RegionEvaluator.Write
// Linux XP2 RVA 0x212c1f0
template<class T, class U>
void RegionEvaluator<T, U>::Write(Serialization::OStream& stream) const {
    stream << 1;
    stream << m_playerId;
    stream << m_regionId;
    stream << m_evaluations;
    stream << m_intermediateData;
    stream << m_hasPositiveEval;
}

// Linux XP2 template RegionEvaluator.toString
// Linux XP2 RVA 0x212c4f0
template<class T, class U>
AutoVariableString RegionEvaluator<T, U>::toString() const {
    AutoVariableString text;
    text.reserve(64);
    text.sprintf("Player %d, region %d, %d evals, %s good spot, Evals: ",
                 int(m_playerId), int(m_regionId), int(m_evaluations.size()),
                 m_hasPositiveEval ? "has" : "no");
    text << m_evaluations;
    text.append(" Scratchpad: ");
    text << m_intermediateData;
    return text;
}

} // namespace GameCore::AI

#include "CivTech/Libs/AutoVariable/ToString_CommonTypes.h"

// Linux XP2 RVA 0x212c4a0
template<class T, class U>
AutoVariableString& operator<<(AutoVariableString& saveTo, const GameCore::AI::RegionEvaluator<T, U>& readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

#include "CivTech/Libs/Serialization/Common/StreamOperators/Stream_TypesContainers.h"

namespace Serialization {

// Linux XP2 RVA 0x212bc70
template<class Site, class Plot>
IStream& operator>>(IStream& stream, GameCore::AI::RegionEvaluator<Site, Plot>& evaluator) {
    evaluator.Read(stream);
    return stream;
}

// Linux XP2 RVA 0x212c1d0
template<class Site, class Plot>
OStream& operator<<(OStream& stream, const GameCore::AI::RegionEvaluator<Site, Plot>& evaluator) {
    evaluator.Write(stream);
    return stream;
}

} // namespace Serialization
