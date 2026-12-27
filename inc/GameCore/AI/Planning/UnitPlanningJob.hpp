#pragma once

#include "Libraries.hpp"

#include "GameCore/AI/Planning/InstanceArray.hpp"
#include "GameCore/AI/Planning/PlannerInUseVector.hpp"
#include "Platform/Job.hpp"
#include "uint32.hpp"

namespace GameCore::AI::Planning {

class UnitPlanningJob : public ::Platform::Job {
    GameCore::AI::Planning::InstanceArray * m_planners;
    GameCore::AI::Planning::PlannerInUseVector * m_availablePlanners;
public:
    // XP2 declaration 0x21bc630
    UnitPlanningJob();
    // XP2 declaration 0x21b9ce0
    void Intialize(GameCore::AI::Planning::InstanceArray * planners, GameCore::AI::Planning::PlannerInUseVector * availablePlanners);
    // XP2 declaration 0x21bc710
    virtual void Execute(const uint32 nThreadID);
};

} // namespace GameCore::AI::Planning
