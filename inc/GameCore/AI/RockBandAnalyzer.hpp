#pragma once

#include "Libraries.hpp"

namespace GameCore::AI { class RockBandAnalysis; }

#include "GameCore/PlayerTypes.hpp"
#include "Platform/Job.hpp"
#include "Types/LinearAlloc/Default.hpp"
#include "Types/Vector.hpp"
#include "uint32.hpp"

namespace GameCore::AI {

class RockBandAnalyzer : public ::Platform::Job {
    ::Types::Vector<GameCore::AI::RockBandAnalysis, ::Types::LinearAlloc::Default<1, 0> > * m_analyzers;
    GameCore::PlayerTypes m_owner;
    bool m_isUpdated;
public:
    // XP2 declaration 0x202b690
    RockBandAnalyzer();
    // XP2 declaration 0x202b6c0
    void Initialize(::Types::Vector<GameCore::AI::RockBandAnalysis, ::Types::LinearAlloc::Default<1, 0> > & analyzers, GameCore::PlayerTypes owner);
    // XP2 declaration 0x202b6d0
    virtual void Execute(const uint32 nThreadID);
    // XP2 declaration 0x20362a0
    void ResetTurn();
    void SetUpdated();
    bool IsUpdated() const;
};

} // namespace GameCore::AI
