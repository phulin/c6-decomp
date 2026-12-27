#pragma once

#include "Libraries.hpp"

namespace GameCore::AI { class CityPlotEvaluation; }

#include "Platform/Job.hpp"
#include "Types/LinearAlloc/Default.hpp"
#include "Types/Vector.hpp"
#include "uint32.hpp"

namespace GameCore::AI {

class CityEvaluationJob : public ::Platform::Job {
    ::Types::Vector<GameCore::AI::CityPlotEvaluation, ::Types::LinearAlloc::Default<1, 0> > * m_evaluations;
    bool m_isUpdated;
public:
    // XP2 declaration 0x1fd3bb0
    CityEvaluationJob();
    // XP2 declaration 0x1fd3be0
    void Initialize(::Types::Vector<GameCore::AI::CityPlotEvaluation, ::Types::LinearAlloc::Default<1, 0> > & evaluations);
    // XP2 declaration 0x1fd3bf0
    virtual void Execute(const uint32 threadId);
    // XP2 declaration 0x1fd0a50
    void ResetTurn();
    // XP2 declaration 0x1fe6430
    void MarkUpdated();
    // XP2 declaration 0x1fd10a0
    bool IsUpdated() const;
};

} // namespace GameCore::AI
