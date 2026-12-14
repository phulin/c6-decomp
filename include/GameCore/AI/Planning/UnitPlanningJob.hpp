#pragma once

#include "Platform/Job.hpp"
#include "Types/Vector.hpp"
#include "XP2/Types.hpp"

namespace GameCore::AI::Planning {

class UnitPlanningJob : public Platform::Job {
public:
    void Intialize(InstanceArray* planners, PlannerInUseVector* availablePlanners);
    UnitPlanningJob() noexcept;
    UnitPlanningJob(UnitPlanningJob&&) noexcept;
    ~UnitPlanningJob() override;
    void Execute(uint32_t nThreadID) override;

private:
    InstanceArray* m_planners{};  // 0x28
    PlannerInUseVector* m_availablePlanners{};  // 0x30
};

} // namespace GameCore::AI::Planning
