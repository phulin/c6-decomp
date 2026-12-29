#include "GameCore/Trade/PathfinderCachingJob.hpp"
#include "GameCore/Trade/Edge.hpp"
#include "GameCore/Trade/Movement.hpp"
#include "GameCore/Trade/MovementPathFinder.hpp"
#include "au/GameCore/Trade/PathfinderCachingJob.cpp.h"

#include "Platform/CompareExchange.hpp"

namespace GameCore::Trade {







// Linux XP2 RVA 0x2bf9630
void PathfinderCachingJob::Execute(const uint32 threadID) {
    MovementPathFinder * pkPathfinder = Movement::Edit().AcquirePathFinder();
    if (pkPathfinder) {
        const unsigned int uiCount = m_pkWorkInUseEntries->size();
        for (std::uint64_t i = 0; i < uiCount; ++i) {
            if (Platform::CompareExchange(
                    reinterpret_cast<volatile int *>(&m_pkWorkInUseEntries->at(i)), 1, 0) == 0)
                Execute(pkPathfinder, m_pkWorkEntries->at(i));
        }
        pkPathfinder->ReleaseLock();
    }
    (void)threadID;
}



} // namespace GameCore::Trade
