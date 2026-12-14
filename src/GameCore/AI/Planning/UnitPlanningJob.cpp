#include "GameCore/AI/Planning/UnitPlanningJob.hpp"
#include "GameCore/AI/Planning/Instance.hpp"

#include <atomic>

namespace GameCore::AI::Planning {

// Linux XP2 RVA 0x21b9ce0
void UnitPlanningJob::Intialize(InstanceArray* planners, PlannerInUseVector* availablePlanners) {
    m_planners = planners;
    m_availablePlanners = availablePlanners;
}

// Linux XP2 RVA 0x21bc630
UnitPlanningJob::UnitPlanningJob() noexcept = default;

// Linux XP2 RVA 0x21bc6c0
UnitPlanningJob::UnitPlanningJob(UnitPlanningJob&&) noexcept = default;

// Linux XP2 RVA 0x21bc6f0
UnitPlanningJob::~UnitPlanningJob() = default;

// Linux XP2 RVA 0x21bc710
void UnitPlanningJob::Execute(uint32_t) {
    const auto count = m_availablePlanners->size();
    for (unsigned i = 0; i < count; ++i) {
        long expected = 0;
        if (std::atomic_ref(m_availablePlanners->at(i)).compare_exchange_strong(expected, 1))
            m_planners->at(i).Execute();
    }
}

} // namespace GameCore::AI::Planning
