#include "GameCore/Trade/PathfinderCachingJob.hpp"
#include "GameCore/Trade/Edge.hpp"
#include "GameCore/Trade/Movement.hpp"
#include "GameCore/Trade/MovementPathFinder.hpp"

__forceinline int C6Cas(volatile int* d, int e, int c) { return ::_InterlockedCompareExchange(reinterpret_cast<volatile long*>(d), e, c); }

namespace GameCore::Trade {

// Linux XP2 RVA 0x2bf9580
PathfinderCachingJob::PathfinderCachingJob() : m_pkWorkEntries(nullptr), m_pkWorkInUseEntries(nullptr) {}

// Linux XP2 RVA 0x2bf95d0
// Linux XP2 RVA 0x2bf9600
PathfinderCachingJob::~PathfinderCachingJob() = default;

// Linux XP2 RVA 0x2bf9620
void PathfinderCachingJob::Initialize(PathfinderCachingJob::WorkEntryArray * pkWorkEntries, PathfinderCachingJob::WorkEntryInUseArray * pkInUseEntries) {
    m_pkWorkEntries = pkWorkEntries;
    m_pkWorkInUseEntries = pkInUseEntries;
}

// Linux XP2 RVA 0x2bf9630
void PathfinderCachingJob::Execute(const uint32 threadID) {
    MovementPathFinder * pkPathfinder = Movement::Edit().AcquirePathFinder();
    if (pkPathfinder) {
        const unsigned int uiCount = m_pkWorkInUseEntries->size();
        for (unsigned long long i = 0; i < uiCount; ++i) {
            if (C6Cas(
                    reinterpret_cast<volatile int *>(&m_pkWorkInUseEntries->at(i)), 1, 0) == 0)
                Execute(pkPathfinder, m_pkWorkEntries->at(i));
        }
        pkPathfinder->ReleaseLock();
    }
    (void)threadID;
}

// Linux XP2 RVA 0x2bf96e0
void PathfinderCachingJob::Execute(MovementPathFinder * pkPathfinder, PathfinderCachingJob::WorkEntry & kEntry) {
    if (pkPathfinder && Movement::TestPath(pkPathfinder, kEntry.m_eOriginPlayer, kEntry.m_kOrigin,
                                           kEntry.m_kDestination, 0, &m_kResults) && kEntry.m_pkEdge)
        kEntry.m_pkEdge->AddNewPathFromCacheResult(m_kResults);
}

} // namespace GameCore::Trade
