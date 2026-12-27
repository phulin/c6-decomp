#pragma once

#include "Libraries.hpp"

namespace GameCore::AI { class PolicyAnalysis; }

#include "Platform/Job.hpp"
#include "Types/LinearAlloc/Default.hpp"
#include "Types/Vector.hpp"
#include "uint32.hpp"

namespace GameCore::AI {

class PolicyAnalyzer : public ::Platform::Job {
    ::Types::Vector<GameCore::AI::PolicyAnalysis, ::Types::LinearAlloc::Default<1, 0> > * m_analyzers;
    bool m_isUpdated;
public:
    // XP2 declaration 0x202b550
    PolicyAnalyzer();
    // XP2 declaration 0x202b580
    void Initialize(::Types::Vector<GameCore::AI::PolicyAnalysis, ::Types::LinearAlloc::Default<1, 0> > & analyzers);
    // XP2 declaration 0x202b590
    virtual void Execute(const uint32 nThreadID);
    // XP2 declaration 0x2036280
    void ResetTurn();
    void SetUpdated();
    // XP2 declaration 0x1fe7220
    bool IsUpdated() const;
};

} // namespace GameCore::AI
