#pragma once

#include "Libraries.hpp"

class FAutoArchive;
namespace GameCore::Pathfinder { class ResultNodeArray; }
namespace GameCore::Trade { class Graph; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "FAutoArchiveClassContainer.hpp"
#include "FAutoVariable.hpp"
#include "GameCore/Trade/PlotIndexArray.hpp"
#include "GameCore/Trade/Route.hpp"
#include "GameCore/Trade/Vertex.hpp"

namespace GameCore::Trade {

struct Edge {
    friend class Graph;
private:
    FAutoArchiveClassContainer<GameCore::Trade::Edge> m_syncArchive;
    FAutoVariable<int, GameCore::Trade::Edge> m_iID;
    FAutoVariable<GameCore::Trade::Route, GameCore::Trade::Edge> m_kMostRecentRoute;
    FAutoVariable<bool, GameCore::Trade::Edge> m_bHasActiveRoute;
    FAutoVariable<int, GameCore::Trade::Edge> m_iRoutesStarted;
    FAutoVariable<int, GameCore::Trade::Edge> m_iRoutesCompleted;
    FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::Trade::Edge> m_vMostRecentPath;
    FAutoVariable<int, GameCore::Trade::Edge> m_iPathTraversalIndex;
    FAutoVariable<bool, GameCore::Trade::Edge> m_bPathTraversalGoingForward;
    FAutoVariable<GameCore::Trade::Vertex, GameCore::Trade::Edge> m_kFromVertex;
    FAutoVariable<GameCore::Trade::Vertex, GameCore::Trade::Edge> m_kToVertex;
public:
    // XP2 declaration 0x2bf8780
    Edge();
    // XP2 declaration 0x2bf8c30
    ~Edge() = default;
    // XP2 declaration 0x2bf8cc0
    Edge(const GameCore::Trade::Edge & rhs);
    // XP2 declaration 0x2bf9100
    GameCore::Trade::Edge & operator=(const GameCore::Trade::Edge & rhs);
    // XP2 declaration 0x2bf9110
    GameCore::Trade::Edge & Assign(const GameCore::Trade::Edge & rhs);
    // XP2 declaration 0x2bf8150
    void Write(::Serialization::OStream & saveTo) const;
    // XP2 declaration 0x2bf83c0
    void Read(::Serialization::IStream & loadFrom);
    // XP2 declaration 0x2bf91c0
    bool IsValid() const;
    // XP2 declaration 0x2bf9210
    int AdvancePathToNextPlot();
    // XP2 declaration 0x2bf84e0
    void AttachAutoArchive();
    // XP2 declaration 0x2bfcc80
    int GetID();
    // XP2 declaration 0x2bf94a0
    void AddNewPathFromCacheResult(const GameCore::Pathfinder::ResultNodeArray & kReversePath);
private:
    // XP2 declaration 0x2bf92f0
    void Initialize(int iID, const GameCore::Trade::Vertex & fromVertex, const GameCore::Trade::Vertex & toVertex);
    // XP2 declaration 0x2bf9350
    void AddNewRoute(const GameCore::Trade::Route & tradeRoute);
    // XP2 declaration 0x2bf9400
    void RemoveCurrentRoute();
    // XP2 declaration 0x2bf9460
    void AddNewPath(const GameCore::Trade::PlotIndexArray & pathPlots);
    // XP2 declaration 0x2bf9570
    FAutoArchive & GetAutoArchive();
};

} // namespace GameCore::Trade
