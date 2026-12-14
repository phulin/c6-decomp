#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Trade {

// Native base: public Platform::Job
class PathfinderCachingJob {
public:
    class WorkEntry;
    // XP2 declaration 0x2bf95d0
    // XP2 declaration 0x2bf9600
    virtual ~PathfinderCachingJob();
private:
    xp2::Type<"GameCore::Trade::PathfinderCachingJob::WorkEntryArray"> * m_pkWorkEntries;  // 0x28
    xp2::Type<"GameCore::Trade::PathfinderCachingJob::WorkEntryInUseArray"> * m_pkWorkInUseEntries;  // 0x30
    xp2::Type<"GameCore::Pathfinder::ResultNodeArray"> m_kResults;  // 0x38
};

class PathfinderCachingJob::WorkEntry {
public:
    // XP2 declaration 0x2bfdc20
    WorkEntry();
    // XP2 declaration 0x2c04c10
    WorkEntry(const PathfinderCachingJob::WorkEntry &);
    // XP2 declaration 0x2c04cd0
    WorkEntry(PathfinderCachingJob::WorkEntry &&);
private:
    GameCore::PlayerTypes m_eOriginPlayer;  // 0x0
    GameCore::PlotCoord m_kOrigin;  // 0x4
    GameCore::PlotCoord m_kDestination;  // 0xc
    GameCore::Trade::Edge * m_pkEdge;  // 0x18
};

} // namespace xp2::GameCore::Trade
