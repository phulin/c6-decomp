#include "Civ6/Src/GameCore/XP2/Common/AI/UnitPlanning_Manager.parts/UnitPlanningJob.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitPlanning_Manager.h"
#include "au/GameCore/AI/Planning/UnitPlanningJob.cpp.h"

#include "Reconstruction/src/Platform/CompareExchange.hpp"

namespace GameCore::AI::Planning {

// Linux XP2 RVA 0x21bc710
void UnitPlanningJob::Execute(const uint32) {
    const uint uiPlannerCount = m_availablePlanners->size();
    for (uint uiIndex = 0; uiIndex < uiPlannerCount; ++uiIndex) {
        if (Platform::CompareExchange(
                reinterpret_cast<volatile int *>(&m_availablePlanners->at(uiIndex)), 1, 0) == 0)
            m_planners->at(uiIndex).Execute();
    }
}

} // namespace GameCore::AI::Planning
