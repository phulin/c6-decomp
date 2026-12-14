#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Trade {

class Edge {
public:
    // XP2 declaration 0x2bf8150
    void Write(Serialization::OStream & saveTo) const;
    // XP2 declaration 0x2bf83c0
    void Read(Serialization::IStream & loadFrom);
    // XP2 declaration 0x2bf8c30
    ~Edge();
private:
    xp2::Type<"FAutoArchiveClassContainer<GameCore::Trade::Edge>"> m_syncArchive;  // 0x0
    xp2::Type<"FAutoVariable<int, GameCore::Trade::Edge>"> m_iID;  // 0x98
    xp2::Type<"FAutoVariable<GameCore::Trade::Route, GameCore::Trade::Edge>"> m_kMostRecentRoute;  // 0xb0
    xp2::Type<"FAutoVariable<bool, GameCore::Trade::Edge>"> m_bHasActiveRoute;  // 0x130
    xp2::Type<"FAutoVariable<int, GameCore::Trade::Edge>"> m_iRoutesStarted;  // 0x148
    xp2::Type<"FAutoVariable<int, GameCore::Trade::Edge>"> m_iRoutesCompleted;  // 0x160
    xp2::Type<"FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::Trade::Edge>"> m_vMostRecentPath;  // 0x178
    xp2::Type<"FAutoVariable<int, GameCore::Trade::Edge>"> m_iPathTraversalIndex;  // 0x1a8
    xp2::Type<"FAutoVariable<bool, GameCore::Trade::Edge>"> m_bPathTraversalGoingForward;  // 0x1c0
    xp2::Type<"FAutoVariable<GameCore::Trade::Vertex, GameCore::Trade::Edge>"> m_kFromVertex;  // 0x1d8
    xp2::Type<"FAutoVariable<GameCore::Trade::Vertex, GameCore::Trade::Edge>"> m_kToVertex;  // 0x1f8
};

} // namespace xp2::GameCore::Trade
