#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "Civ6/Src/GameCore/XP2/Common/AI/UnitPlanning_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitPlanning_Manager.parts/PlannerInUseVector.hpp"
#include "CivTech/Libs/Platform/MultiPlatform/Platform_TBBJobManager.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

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
