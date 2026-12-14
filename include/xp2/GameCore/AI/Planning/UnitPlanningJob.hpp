#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::AI::Planning {

// Native base: public Platform::Job
class UnitPlanningJob {
public:
    // XP2 declaration 0x21b9ce0
    void Intialize(GameCore::AI::Planning::InstanceArray * planners, GameCore::AI::Planning::PlannerInUseVector * availablePlanners);
    // XP2 declaration 0x21bc630
    UnitPlanningJob();
    // XP2 declaration 0x21bc6c0
    UnitPlanningJob(GameCore::AI::Planning::UnitPlanningJob &&);
    // XP2 declaration 0x21bc6f0
    virtual ~UnitPlanningJob();
    // XP2 declaration 0x21bc710
    virtual void Execute(const uint32_t nThreadID);
private:
    GameCore::AI::Planning::InstanceArray * m_planners;  // 0x28
    GameCore::AI::Planning::PlannerInUseVector * m_availablePlanners;  // 0x30
};

} // namespace xp2::GameCore::AI::Planning
