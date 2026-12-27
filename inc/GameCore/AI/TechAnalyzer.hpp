#pragma once

#include "Libraries.hpp"

namespace GameCore::AI { class TechTreeAnalysis; }

#include "Platform/Job.hpp"
#include "Types/LinearAlloc/Default.hpp"
#include "Types/Vector.hpp"
#include "uint32.hpp"

namespace GameCore::AI {

class TechAnalyzer : public ::Platform::Job {
    ::Types::Vector<GameCore::AI::TechTreeAnalysis, ::Types::LinearAlloc::Default<1, 0> > * m_analyzers;
    bool m_isUpdated;
public:
    // XP2 declaration 0x21849d0
    TechAnalyzer();
    // XP2 declaration 0x2184a00
    void Initialize(::Types::Vector<GameCore::AI::TechTreeAnalysis, ::Types::LinearAlloc::Default<1, 0> > & analyzers);
    // XP2 declaration 0x2184a10
    virtual void Execute(const uint32 nThreadID);
    // XP2 declaration 0x2191740
    void ResetTurn();
    // XP2 declaration 0x218a3f0
    void SetUpdated();
    // XP2 declaration 0x1fe7210
    bool IsUpdated() const;
};

} // namespace GameCore::AI
