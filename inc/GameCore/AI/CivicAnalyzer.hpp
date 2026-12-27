#pragma once

#include "Libraries.hpp"

namespace GameCore::AI { class CivicAnalysis; }

#include "Platform/Job.hpp"
#include "Types/LinearAlloc/Default.hpp"
#include "Types/Vector.hpp"
#include "uint32.hpp"

namespace GameCore::AI {

class CivicAnalyzer : public ::Platform::Job {
    ::Types::Vector<GameCore::AI::CivicAnalysis, ::Types::LinearAlloc::Default<1, 0> > * m_analyzers;
    bool m_isUpdated;
public:
    // XP2 declaration 0x202b490
    CivicAnalyzer();
    // XP2 declaration 0x202b4c0
    void Initialize(::Types::Vector<GameCore::AI::CivicAnalysis, ::Types::LinearAlloc::Default<1, 0> > & analyzers);
    // XP2 declaration 0x202b4d0
    virtual void Execute(const uint32 nThreadID);
    // XP2 declaration 0x2036270
    void ResetTurn();
    void SetUpdated();
    // XP2 declaration 0x203bd60
    bool IsUpdated() const;
};

} // namespace GameCore::AI
