#pragma once

#include "Libraries.hpp"

namespace GameCore::Trade { struct Edge; }
namespace GameCore::Trade { class MovementPathFinder; }

#include "GameCore/Pathfinder/ResultNodeArray.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "GameCore/PlotCoord.hpp"
#include "Platform/Job.hpp"
#include "Types/LinearAlloc/Default.hpp"
#include "Types/Vector.hpp"
#include "uint32.hpp"

namespace GameCore::Trade {

class PathfinderCachingJob : public ::Platform::Job {
public:
    struct WorkEntry;
private:
    using WorkEntryArray = ::Types::Vector<GameCore::Trade::PathfinderCachingJob::WorkEntry, ::Types::LinearAlloc::Default<1, 0> >;
    using WorkEntryInUseArray = ::Types::Vector<std::int64_t, ::Types::LinearAlloc::Default<1, 0> >;
public:
    struct WorkEntry {
        GameCore::PlayerTypes m_eOriginPlayer;
        GameCore::PlotCoord m_kOrigin;
        GameCore::PlotCoord m_kDestination;
        GameCore::Trade::Edge * m_pkEdge;
    };
private:
    GameCore::Trade::PathfinderCachingJob::WorkEntryArray * m_pkWorkEntries;
    GameCore::Trade::PathfinderCachingJob::WorkEntryInUseArray * m_pkWorkInUseEntries;
    GameCore::Pathfinder::ResultNodeArray m_kResults;
public:
    // XP2 declaration 0x2bf9580
    PathfinderCachingJob();
    // XP2 declaration 0x2bf95d0
    // XP2 declaration 0x2bf9600
    virtual ~PathfinderCachingJob() = default;
    // XP2 declaration 0x2bf9620
    void Initialize(GameCore::Trade::PathfinderCachingJob::WorkEntryArray * pkWorkEntries, GameCore::Trade::PathfinderCachingJob::WorkEntryInUseArray * pkInUseEntries);
    // XP2 declaration 0x2bf9630
    virtual void Execute(const uint32 threadID);
    // XP2 declaration 0x2bf96e0
    void Execute(GameCore::Trade::MovementPathFinder * pkPathfinder, GameCore::Trade::PathfinderCachingJob::WorkEntry & kEntry);
};

} // namespace GameCore::Trade
