#include "GameCore/Map/IInstance.inl"
#include "GameCore/Map/PlotIndex.inl"
#include "GameCore/Unit/ConductRaid.inl"
#include "GameCore/AI/UnitInfluenceJob.inl"
#include "au/GameCore/AI/UnitInfluenceJob.cpp.h"

__forceinline int C6Cas(volatile int* d, int e, int c) { return ::_InterlockedCompareExchange(reinterpret_cast<volatile long*>(d), e, c); }

namespace GameCore::AI {



// Linux XP2 RVA 0x21434c0
void UnitInfluenceJob::Execute(const uint32) {
    const uint uiCount = m_paAvailableUnits->size();
    for (uint uiIndex = 0; uiIndex < uiCount; ++uiIndex) {
        if (C6Cas(
                reinterpret_cast<volatile int *>(&m_paAvailableUnits->at(uiIndex)), 1, 0) == 0)
            ExecuteIndex(uiIndex);
    }
}

} // namespace GameCore::AI
