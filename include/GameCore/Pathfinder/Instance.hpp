#pragma once

#include "XP2/Types.hpp"
#include "Types/Vector.hpp"

namespace GameCore::Pathfinder {

class Instance {
    using WorkingNodeStack = ::Types::Vector<WorkingNode*, ::Types::LinearAlloc::Default<1, 0>>;
public:
    // XP2 declaration 0x2a50500
    // XP2 declaration 0x2a50570
    virtual ~Instance();
private:
    GameCore::Pathfinder::APointDelegate udIsPathDest;  // 0x8
    GameCore::Pathfinder::APointDelegate udDestValid;  // 0x20
    GameCore::Pathfinder::AHeuristicDelegate udHeuristic;  // 0x38
    GameCore::Pathfinder::ACostDelegate udCost;  // 0x50
    GameCore::Pathfinder::AValidDelegate udValid;  // 0x68
    GameCore::Pathfinder::ANotifyChildDelegate udNotifyChild;  // 0x80
    GameCore::Pathfinder::ANotifyListDelegate udNotifyList;  // 0x98
    GameCore::Pathfinder::ANumExtraChildrenDelegate udNumExtraChildrenDelegate;  // 0xb0
    GameCore::Pathfinder::AGetExtraChildDelegate udGetExtraChildDelegate;  // 0xc8
    GameCore::Pathfinder::ABeginDelegate udInitializeDelegate;  // 0xe0
    GameCore::Pathfinder::AEndDelegate udUninitializeDelegate;  // 0xf8
    const void * m_pData;  // 0x110
    int m_iColumns;  // 0x118
    int m_iRows;  // 0x11c
    int m_iXstart;  // 0x120
    int m_iYstart;  // 0x124
    int m_iXdest;  // 0x128
    int m_iYdest;  // 0x12c
    int m_iInfo;  // 0x130
    bool m_bWrapX;  // 0x134
    bool m_bWrapY;  // 0x135
    bool m_bForceReset;  // 0x136
    bool m_bIsMPCacheSafe;  // 0x137
    bool m_bDataChangeInvalidatesCache;  // 0x138
    bool m_bAbort;  // 0x139
    GameCore::Pathfinder::WorkingNode * m_pOpen;  // 0x140
    GameCore::Pathfinder::WorkingNode * m_pOpenTail;  // 0x148
    GameCore::Pathfinder::WorkingNode * m_pClosed;  // 0x150
    GameCore::Pathfinder::WorkingNode * m_pBest;  // 0x158
    WorkingNodeStack m_kStack;  // 0x160
    GameCore::Pathfinder::WorkingNode ** m_ppaaNodes;  // 0x178
    Platform::CriticalSection m_kLock;  // 0x180
    void * m_pScratchPtr1;  // 0x1c0
    void * m_pScratchPtr2;  // 0x1c8
    char m_ScratchBuffer[512];  // 0x1d0
};

} // namespace GameCore::Pathfinder
