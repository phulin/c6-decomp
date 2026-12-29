#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::City { class Instance; }
namespace GameCore::Formation { class Instance; }
namespace GameCore::Map { class Instance; }
namespace GameCore::Map::Plot { class Instance; }
namespace GameCore::Pathfinder { class Instance; }
namespace GameCore::Pathfinder { class ResultNodeArray; }
namespace GameCore::Pathfinder { class WorkingNode; }
namespace GameCore { struct PlotCoord; }
namespace GameCore::Trade { class MovementPathFinder; }

#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Trade {

class Movement {
    enum class Modifiers : int { NO_MODIFIERS = 0, };
    using MovementPathFinderPtr = std::unique_ptr<GameCore::Trade::MovementPathFinder, std::default_delete<GameCore::Trade::MovementPathFinder> >;
    using PathFinderArray = std::vector<std::unique_ptr<GameCore::Trade::MovementPathFinder, std::default_delete<GameCore::Trade::MovementPathFinder> >, std::allocator<std::unique_ptr<GameCore::Trade::MovementPathFinder, std::default_delete<GameCore::Trade::MovementPathFinder> > > >;
protected:
    GameCore::Map::Instance * m_pkParent;
    GameCore::Trade::Movement::PathFinderArray m_kPathFinders;
    uint m_uiMaxPathFinders;
    static GameCore::Trade::Movement ms_kInstance;
public:
    // XP2 declaration 0x2c0f420
    Movement();
    // XP2 declaration 0x2c0f440
    ~Movement();
    // XP2 declaration 0x2c0f450
    void Initialize(GameCore::Map::Instance * pkParent);
    // XP2 declaration 0x2c10190
    void Initialize();
    // XP2 declaration 0x2c101e0
    void Uninitialize();
    // XP2 declaration 0x2c101d0
    void SetMaxPathFinders(uint uiMaxPathFinders);
    // XP2 declaration 0x2c10230
    uint GetMaxPathFinders() const;
    // XP2 declaration 0x2c10290
    static void MoveTo(GameCore::Formation::Instance * pkFormation, const GameCore::PlotCoord & kLocation);
    static void MoveTo(GameCore::Formation::Instance *, int, int);
    static void MoveTo(GameCore::Formation::Instance *, const GameCore::Map::Plot::Instance *);
    // XP2 declaration 0x2c10620
    static bool TestPath(GameCore::PlayerTypes ePlayer, const GameCore::PlotCoord & kFromLocation, const GameCore::PlotCoord & kToLocation, uint uiModifiers, GameCore::Pathfinder::ResultNodeArray * pkPath);
    // XP2 declaration 0x2c10690
    static bool TestPath(GameCore::Trade::MovementPathFinder * pkPathFinder, GameCore::PlayerTypes ePlayer, const GameCore::PlotCoord & kFromLocation, const GameCore::PlotCoord & kToLocation, uint uiModifiers, GameCore::Pathfinder::ResultNodeArray * pkPath);
    // XP2 declaration 0x26677e0
    static GameCore::Trade::Movement & GetInstance();
    static const GameCore::Trade::Movement & Get();
    // XP2 declaration 0x2bfd3a0
    static GameCore::Trade::Movement & Edit();
    // XP2 declaration 0x2c106c0
    bool GeneratePath(GameCore::Trade::MovementPathFinder * pkPathFinder, GameCore::PlayerTypes ePlayer, const GameCore::PlotCoord & kFromLocation, const GameCore::PlotCoord & kToLocation, uint uiModifiers, GameCore::Pathfinder::ResultNodeArray * pkPath);
    // XP2 declaration 0x2c0f8c0
    int PathDest(int iToX, int iToY, const void * pointer, GameCore::Pathfinder::Instance * pkFinder);
    // XP2 declaration 0x2c0f900
    int PathDestValid(int iToX, int iToY, const void * pointer, GameCore::Pathfinder::Instance * pkFinder);
    // XP2 declaration 0x2c10730
    int PathHeuristic(int iFromX, int iFromY, int iToX, int iToY, GameCore::FixedPoint cost);
    // XP2 declaration 0x2c0f910
    GameCore::FixedPoint PathCost(GameCore::Pathfinder::WorkingNode * pkParent, GameCore::Pathfinder::WorkingNode * pkNode, int data, const void * pointer, GameCore::Pathfinder::Instance * pkFinder);
    // XP2 declaration 0x2c0fb10
    int PathValid(GameCore::Pathfinder::WorkingNode * pkParent, GameCore::Pathfinder::WorkingNode * pkCheckNode, int data, const void * pointer, GameCore::Pathfinder::Instance * pkFinder);
    // XP2 declaration 0x2c0fe60
    int PathAdd(GameCore::Pathfinder::WorkingNode * pkParent, GameCore::Pathfinder::WorkingNode * pkNode, int data, const void * pointer, GameCore::Pathfinder::Instance * pkFinder);
    // XP2 declaration 0x2c0ff00
    void PathInitialize(const void * pointer, GameCore::Pathfinder::Instance * pkFinder);
    // XP2 declaration 0x2c100d0
    void PathUninitialize(const void * pointer, GameCore::Pathfinder::Instance * pkFinder);
    // XP2 declaration 0x2c10740
    void CalculateMovementPoints(GameCore::Pathfinder::WorkingNode * pkParent, GameCore::Pathfinder::WorkingNode * pkNode, const void * pointer, GameCore::Pathfinder::Instance * pkFinder);
    // XP2 declaration 0x2c100e0
    int PathNodeExtraChildrenCount(GameCore::Pathfinder::WorkingNode * pkNode, GameCore::Pathfinder::Instance * pkFinder);
    // XP2 declaration 0x2c10110
    int PathNodeGetExtraChildren(GameCore::Pathfinder::WorkingNode * pkNode, int iIndex, int & x, int & y, GameCore::Pathfinder::Instance * pkFinder);
    // XP2 declaration 0x2c10500
    static GameCore::City::Instance * GetNearestPlayerCity(GameCore::PlayerTypes ePlayer, GameCore::PlotCoord kLocation, int iMaxDistance);
    // XP2 declaration 0x2c10240
    GameCore::Trade::MovementPathFinder * AcquirePathFinder();
protected:
    // XP2 declaration 0x2c10b60
    static bool IsOnlyLandPlot(const GameCore::Map::Plot::Instance * pkPlot);
    // XP2 declaration 0x2c10b00
    static bool IsOnlyWaterPlot(const GameCore::Map::Plot::Instance * pkPlot);
    // XP2 declaration 0x2c10aa0
    static bool IsHardDomainTransition(const GameCore::Map::Plot::Instance * pkFromPlot, const GameCore::Map::Plot::Instance * pkToPlot);
};

inline Movement & Movement::GetInstance() {
    return ms_kInstance;
}
}
namespace GameCore::Trade {
inline Movement & Movement::Edit() {
    return ms_kInstance;
}
}
namespace GameCore::Trade {
inline Movement::Movement() : m_pkParent(nullptr), m_uiMaxPathFinders(1) {}
}

namespace GameCore::Trade {
inline Movement::~Movement() = default;
}
