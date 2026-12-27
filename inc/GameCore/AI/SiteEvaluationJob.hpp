#pragma once

#include "Libraries.hpp"

class AutoVariableString;
namespace GameCore::AI { class CityPlanner; }
namespace GameCore::AI { struct PlotEvaluation; }
namespace GameCore::Map::Plot { class Instance; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "GameCore/FeatureTypes.hpp"
#include "GameCore/FixedPoint.hpp"
#include "GameCore/IDType.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/ResourceTypes.hpp"
#include "GameCore/TerrainTypes.hpp"
#include "GameCore/YieldTypes.hpp"
#include "Platform/Job.hpp"
#include "Types/LinearAlloc/Default.hpp"
#include "Types/Vector.hpp"
#include "uint.hpp"
#include "uint32.hpp"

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
