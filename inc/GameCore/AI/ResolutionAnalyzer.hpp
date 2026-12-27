#pragma once

#include "Libraries.hpp"

namespace GameCore::AI { class ResolutionAnalysis; }

#include "Platform/Job.hpp"
#include "Types/LinearAlloc/Default.hpp"
#include "Types/Vector.hpp"
#include "uint32.hpp"

namespace GameCore::AI {

class ResolutionAnalyzer : public ::Platform::Job {
    ::Types::Vector<GameCore::AI::ResolutionAnalysis, ::Types::LinearAlloc::Default<1, 0> > * m_analyzers;
    bool m_isUpdated;
public:
    // XP2 declaration 0x202b600
    ResolutionAnalyzer();
    // XP2 declaration 0x202b630
    void Initialize(::Types::Vector<GameCore::AI::ResolutionAnalysis, ::Types::LinearAlloc::Default<1, 0> > & analyzers);
    // XP2 declaration 0x202b640
    virtual void Execute(const uint32 nThreadID);
    // XP2 declaration 0x2036290
    void ResetTurn();
    void SetUpdated();
    bool IsUpdated() const;
};

} // namespace GameCore::AI
