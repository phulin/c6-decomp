#pragma once

#include "Libraries.hpp"

class AutoVariableString;
namespace GameCore::Map::Plot { class Instance; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "GameCore/IDType.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "Platform/Job.hpp"
#include "Types/LinearAlloc/Default.hpp"
#include "Types/Vector.hpp"
#include "uint.hpp"
#include "uint32.hpp"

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
    RegionEvaluator::EvalVector m_evaluations;
    RegionEvaluator::EvalFcn m_evaluator;
    U m_intermediateData;
    bool m_hasPositiveEval;
    bool m_hasCompleted;
public:
    // XP2 declaration 0x2131b70
    // XP2 declaration 0x283dc10
    RegionEvaluator();
    // XP2 declaration 0x2127af0
    // XP2 declaration 0x2832ad0
    void Initialize(GameCore::PlayerTypes player, GameCore::IDType region, RegionEvaluator::EvalFcn evaluator, RegionEvaluator::InitFcn initializor);
    // XP2 declaration 0x2128950
    void InitializeFromLoad(RegionEvaluator::EvalFcn evaluator);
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
    RegionEvaluator::iterator begin();
    // XP2 declaration 0x2127cf0
    RegionEvaluator::const_iterator begin() const;
    // XP2 declaration 0x2832e00
    RegionEvaluator::iterator end();
    // XP2 declaration 0x2127d00
    RegionEvaluator::const_iterator end() const;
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
