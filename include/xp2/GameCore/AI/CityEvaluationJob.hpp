#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::AI {

// Native base: public Platform::Job
class CityEvaluationJob {
public:
    // XP2 declaration 0x1fd3bb0
    CityEvaluationJob();
    // XP2 declaration 0x1fd3be0
    // DWARF: void Initialize(Types::Vector<GameCore::AI::CityPlotEvaluation, Types::LinearAlloc::Default<1, 0> > & evaluations);
    void Initialize(xp2::Type<"Types::Vector<GameCore::AI::CityPlotEvaluation, Types::LinearAlloc::Default<1, 0> >"> & evaluations);
    // XP2 declaration 0x1fe6ae0
    virtual ~CityEvaluationJob();
private:
    xp2::Type<"Types::Vector<GameCore::AI::CityPlotEvaluation, Types::LinearAlloc::Default<1, 0> >"> * m_evaluations;  // 0x28
    bool m_isUpdated;  // 0x30
};

} // namespace xp2::GameCore::AI
