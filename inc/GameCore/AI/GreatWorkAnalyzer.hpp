#pragma once

#include "Libraries.hpp"

namespace GameCore::AI { class GreatWorkCollectionAnalysis; }

#include "Platform/Job.hpp"
#include "Types/LinearAlloc/Default.hpp"
#include "Types/Vector.hpp"

namespace GameCore::AI {

class GreatWorkAnalyzer : public ::Platform::Job {
    ::Types::Vector<GameCore::AI::GreatWorkCollectionAnalysis, ::Types::LinearAlloc::Default<1, 0> > * m_analyzers;
    bool m_isUpdated;
public:
    // XP2 declaration 0x202b520
    GreatWorkAnalyzer();
};

} // namespace GameCore::AI
