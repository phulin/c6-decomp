#include "GameCore/AI/Planning/UnitPlanningJob.hpp"
#include "GameCore/AI/Planning/Instance.hpp"

extern "C" int _InterlockedCompareExchange(volatile int * destination, int exchange, int comparand);

namespace GameCore::AI::Planning {

// Linux XP2 RVA 0x21b9ce0
void UnitPlanningJob::Intialize(InstanceArray * planners, PlannerInUseVector * availablePlanners) {
    m_planners = planners;
    m_availablePlanners = availablePlanners;
}

// Linux XP2 RVA 0x21bc630
UnitPlanningJob::UnitPlanningJob() : m_planners(nullptr), m_availablePlanners(nullptr) {}

// Linux XP2 RVA 0x21bc710
void UnitPlanningJob::Execute(const uint32) {
    const uint uiPlannerCount = m_availablePlanners->size();
    for (uint uiIndex = 0; uiIndex < uiPlannerCount; ++uiIndex) {
        if (_InterlockedCompareExchange(
                reinterpret_cast<volatile int *>(&m_availablePlanners->at(uiIndex)), 1, 0) == 0)
            m_planners->at(uiIndex).Execute();
    }
}

} // namespace GameCore::AI::Planning
