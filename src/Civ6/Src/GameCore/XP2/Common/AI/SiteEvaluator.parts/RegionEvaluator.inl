#pragma once

#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Region_Container.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"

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
