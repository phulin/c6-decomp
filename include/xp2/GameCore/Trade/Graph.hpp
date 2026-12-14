#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Trade {

class Graph {
public:
    // XP2 declaration 0x2bf9940
    ~Graph();
    // XP2 declaration 0x2bfbc80
    // DWARF: FAutoArchive * CreateEdge(FAutoArchiveHeader & archiveHeader, Serialization::IStream & archiveData);
    xp2::Type<"FAutoArchive"> * CreateEdge(xp2::Type<"FAutoArchiveHeader"> & archiveHeader, Serialization::IStream & archiveData);
    // XP2 declaration 0x2bfbdc0
    // DWARF: bool DestroyEdge(FAutoArchiveHeader & destroyArchive);
    bool DestroyEdge(xp2::Type<"FAutoArchiveHeader"> & destroyArchive);
    // XP2 declaration 0x2bfbec0
    // DWARF: void EdgeVertexesChanged(FAutoVariableBase * desyncedVariableBase);
    void EdgeVertexesChanged(xp2::Type<"FAutoVariableBase"> * desyncedVariableBase);
private:
    xp2::Type<"FAutoArchiveClassContainer<GameCore::Trade::Graph>"> m_syncArchive;  // 0x0
    xp2::Type<"FAutoVariable<int, GameCore::Trade::Graph>"> m_iTotalEdgesCreated;  // 0x98
    xp2::Type<"Types::BlockAllocator<GameCore::Trade::Edge, 4096, Platform::StaticHeapAllocator<51, 0>, 8>"> m_kEdgeAlloc;  // 0xb0
    xp2::Type<"GameCore::Trade::Graph::IDMap"> m_kEdgeMap;  // 0xd0
    xp2::Type<"GameCore::Trade::Graph::OuterMap"> m_kOriginMap;  // 0xf8
    xp2::Type<"GameCore::Trade::Graph::OuterMap"> m_kDestinationMap;  // 0x120
    Platform::JobSet m_kJobs;  // 0x148
    Platform::JobListHandle m_kJobList;  // 0x158
};

} // namespace xp2::GameCore::Trade
