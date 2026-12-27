#pragma once
#include "GameCore/Trade/PathfinderCachingJob.hpp"
namespace GameCore::Trade {
inline PathfinderCachingJob::PathfinderCachingJob() : m_pkWorkEntries(nullptr), m_pkWorkInUseEntries(nullptr) {}
}
namespace GameCore::Trade {
inline PathfinderCachingJob::~PathfinderCachingJob() = default;
}
namespace GameCore::Trade {
inline void PathfinderCachingJob::Initialize(PathfinderCachingJob::WorkEntryArray * pkWorkEntries, PathfinderCachingJob::WorkEntryInUseArray * pkInUseEntries) {
    m_pkWorkEntries = pkWorkEntries;
    m_pkWorkInUseEntries = pkInUseEntries;
}
}
