#pragma once

#include "GameCore/AI/Planning/UnitPlanningJob.hpp"

namespace GameCore::AI::Planning {

// Linux XP2 RVA 0x21b9ce0
inline void UnitPlanningJob::Intialize(InstanceArray * planners, PlannerInUseVector * availablePlanners) {
    m_planners = planners;
    m_availablePlanners = availablePlanners;
}

} // namespace GameCore::AI::Planning
