#include "GameCore/AI/Planning/UnitPlanningJob.inl"
#include "GameCore/AI/Planning/Instance.hpp"

__forceinline int C6Cas(volatile int* d, int e, int c) { return ::_InterlockedCompareExchange(reinterpret_cast<volatile long*>(d), e, c); }

namespace GameCore::AI::Planning {

// Linux XP2 RVA 0x21bc630
UnitPlanningJob::UnitPlanningJob() : m_planners(nullptr), m_availablePlanners(nullptr) {}

// Linux XP2 RVA 0x21bc710
void UnitPlanningJob::Execute(const uint32) {
    const uint uiPlannerCount = m_availablePlanners->size();
    for (uint uiIndex = 0; uiIndex < uiPlannerCount; ++uiIndex) {
        if (C6Cas(
                reinterpret_cast<volatile int *>(&m_availablePlanners->at(uiIndex)), 1, 0) == 0)
            m_planners->at(uiIndex).Execute();
    }
}

} // namespace GameCore::AI::Planning
