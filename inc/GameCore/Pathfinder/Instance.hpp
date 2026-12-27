#pragma once

#include "Libraries.hpp"

namespace GameCore::Pathfinder { class InitializationParameters; }
namespace GameCore::Pathfinder { class ResultNodeArray; }
namespace GameCore::Pathfinder { class WorkingNode; }

#include "GameCore/FixedPoint.hpp"
#include "GameCore/Pathfinder/ABeginDelegate.hpp"
#include "GameCore/Pathfinder/ACostDelegate.hpp"
#include "GameCore/Pathfinder/AEndDelegate.hpp"
#include "GameCore/Pathfinder/AGetExtraChildDelegate.hpp"
#include "GameCore/Pathfinder/AHeuristicDelegate.hpp"
#include "GameCore/Pathfinder/ANotifyChildDelegate.hpp"
#include "GameCore/Pathfinder/ANotifyListDelegate.hpp"
#include "GameCore/Pathfinder/ANumExtraChildrenDelegate.hpp"
#include "GameCore/Pathfinder/APointDelegate.hpp"
#include "GameCore/Pathfinder/AValidDelegate.hpp"
#include "Platform/CriticalSection.hpp"
#include "Types/LinearAlloc/Default.hpp"
#include "Types/Vector.hpp"
#include "fastdelegate/FastDelegate2.hpp"
#include "fastdelegate/FastDelegate4.hpp"
#include "fastdelegate/FastDelegate5.hpp"

namespace GameCore::Pathfinder {

class alignas(16) Instance {
    using WorkingNodeStack = ::Types::Vector<GameCore::Pathfinder::WorkingNode *, ::Types::LinearAlloc::Default<1, 0> >;
protected:
    GameCore::Pathfinder::APointDelegate udIsPathDest;
    GameCore::Pathfinder::APointDelegate udDestValid;
    GameCore::Pathfinder::AHeuristicDelegate udHeuristic;
    GameCore::Pathfinder::ACostDelegate udCost;
    GameCore::Pathfinder::AValidDelegate udValid;
    GameCore::Pathfinder::ANotifyChildDelegate udNotifyChild;
    GameCore::Pathfinder::ANotifyListDelegate udNotifyList;
    GameCore::Pathfinder::ANumExtraChildrenDelegate udNumExtraChildrenDelegate;
    GameCore::Pathfinder::AGetExtraChildDelegate udGetExtraChildDelegate;
    GameCore::Pathfinder::ABeginDelegate udInitializeDelegate;
    GameCore::Pathfinder::AEndDelegate udUninitializeDelegate;
    const void * m_pData;
    int m_iColumns;
    int m_iRows;
    int m_iXstart;
    int m_iYstart;
    int m_iXdest;
    int m_iYdest;
    int m_iInfo;
    bool m_bWrapX;
    bool m_bWrapY;
    bool m_bForceReset;
    bool m_bIsMPCacheSafe;
    bool m_bDataChangeInvalidatesCache;
    bool m_bAbort;
    GameCore::Pathfinder::WorkingNode * m_pOpen;
    GameCore::Pathfinder::WorkingNode * m_pOpenTail;
    GameCore::Pathfinder::WorkingNode * m_pClosed;
    GameCore::Pathfinder::WorkingNode * m_pBest;
    GameCore::Pathfinder::Instance::WorkingNodeStack m_kStack;
    GameCore::Pathfinder::WorkingNode ** m_ppaaNodes;
    ::Platform::CriticalSection m_kLock;
    void * m_pScratchPtr1;
    void * m_pScratchPtr2;
    char m_ScratchBuffer[512];
public:
    // XP2 declaration 0x2a50340
    Instance();
    // XP2 declaration 0x2a50500
    // XP2 declaration 0x2a50570
    virtual ~Instance();
    // XP2 declaration 0x2a50650
    virtual void Initialize(const GameCore::Pathfinder::InitializationParameters & kParams);
    // XP2 declaration 0x2a50590
    virtual void Uninitialize();
    // XP2 declaration 0x2a50910
    void GetLock();
    // XP2 declaration 0x2a50920
    bool TryLock();
    // XP2 declaration 0x2a50930
    void ReleaseLock();
    // XP2 declaration 0x2a50940
    bool GeneratePath(int iXstart, int iYstart, int iXdest, int iYdest, int iInfo, bool bReuse);
    // XP2 declaration 0x294abf0
    GameCore::Pathfinder::WorkingNode * GetLastNode();
    bool IsPathStart(int, int);
    // XP2 declaration 0x294ae00
    bool IsPathDest(int iX, int iY);
    // XP2 declaration 0x294aac0
    int GetHeight() const;
    // XP2 declaration 0x294aab0
    int GetWidth() const;
    // XP2 declaration 0x2d063e0
    bool IsWrapX() const;
    // XP2 declaration 0x2d063f0
    bool IsWrapY() const;
    // XP2 declaration 0x294aad0
    void SetWrap(bool bWrapX, bool bWrapY);
    // XP2 declaration 0x2c10d80
    int GetStartX() const;
    // XP2 declaration 0x2c10d90
    int GetStartY() const;
    // XP2 declaration 0x294ac20
    int GetDestX() const;
    // XP2 declaration 0x294ac30
    int GetDestY() const;
    // XP2 declaration 0x294a960
    int GetInfo() const;
    // XP2 declaration 0x294aae0
    void ForceReset();
    // XP2 declaration 0x2a545e0
    void SetData(const void * pData);
    bool IsMPCacheSafe() const;
    bool SetMPCacheSafe(bool);
    bool GetDataChangeInvalidatesCache() const;
    bool SetDataChangeInvalidatesCache(bool);
    bool GetAbort() const;
    // XP2 declaration 0x294add0
    void SetAbort(bool bState);
    GameCore::Pathfinder::APointDelegate GetIsPathDestDelegate();
    // XP2 declaration 0x2949c00
    GameCore::Pathfinder::APointDelegate SetIsPathDestDelegate(GameCore::Pathfinder::APointDelegate newIsPathDestDelegate);
    GameCore::Pathfinder::APointDelegate GetDestValidDelegate();
    // XP2 declaration 0x294a080
    GameCore::Pathfinder::APointDelegate SetDestValidDelegate(GameCore::Pathfinder::APointDelegate newDestValidDelegate);
    GameCore::Pathfinder::AHeuristicDelegate GetHeuristicDelegate();
    // XP2 declaration 0x294a1e0
    GameCore::Pathfinder::AHeuristicDelegate SetHeuristicDelegate(GameCore::Pathfinder::AHeuristicDelegate newHeuristicDelegate);
    GameCore::Pathfinder::ACostDelegate GetCostDelegate();
    GameCore::Pathfinder::ACostDelegate SetCostDelegate(GameCore::Pathfinder::ACostDelegate);
    GameCore::Pathfinder::AValidDelegate GetValidDelegate();
    // XP2 declaration 0x2949c60
    GameCore::Pathfinder::AValidDelegate SetValidDelegate(GameCore::Pathfinder::AValidDelegate newValidDelegate);
    GameCore::Pathfinder::ANotifyChildDelegate GetNotifyChildDelegate();
    // XP2 declaration 0x2949ee0
    GameCore::Pathfinder::ANotifyChildDelegate SetNotifyChildDelegate(GameCore::Pathfinder::ANotifyChildDelegate newNotifyChildDelegate);
    GameCore::Pathfinder::ANotifyListDelegate GetNotifyListDelegate();
    // XP2 declaration 0x2949ca0
    GameCore::Pathfinder::ANotifyListDelegate SetNotifyListDelegate(GameCore::Pathfinder::ANotifyListDelegate newNotifyListDelegate);
    GameCore::Pathfinder::ANumExtraChildrenDelegate GetNumExtraChildrenDelegate();
    GameCore::Pathfinder::ANumExtraChildrenDelegate SetNumExtraChildrenDelegate(GameCore::Pathfinder::ANumExtraChildrenDelegate);
    GameCore::Pathfinder::AGetExtraChildDelegate GetExtraChildGetterDelegate();
    GameCore::Pathfinder::AGetExtraChildDelegate SetExtraChildGetterDelegate(GameCore::Pathfinder::AGetExtraChildDelegate);
    // XP2 declaration 0x294a0d0
    GameCore::Pathfinder::ABeginDelegate GetInitializeDelegate();
    // XP2 declaration 0x294a0f0
    GameCore::Pathfinder::ABeginDelegate SetInitializeDelegate(GameCore::Pathfinder::ABeginDelegate newInitializeDelegate);
    GameCore::Pathfinder::AEndDelegate GetUninitializeDelegate();
    GameCore::Pathfinder::AEndDelegate SetUninitializeDelegate(GameCore::Pathfinder::AEndDelegate);
    // XP2 declaration 0x2a517c0
    void AddToOpen(GameCore::Pathfinder::WorkingNode * addnode);
    // XP2 declaration 0x2a51c90
    static void CopyPath(const GameCore::Pathfinder::WorkingNode * pkEndNode, GameCore::Pathfinder::ResultNodeArray & kPathArray);
    // XP2 declaration 0x2a51d30
    static int GetPathTurns(const GameCore::Pathfinder::WorkingNode * pkEndNode);
    // XP2 declaration 0x294a930
    void * GetScratchPointer1();
    // XP2 declaration 0x2949bf0
    void SetScratchPointer1(void * pPtr);
    void * GetScratchPointer2();
    // XP2 declaration 0x294ab80
    void SetScratchPointer2(void * pPtr);
    // XP2 declaration 0x294a950
    void * GetScratchBuffer();
protected:
    // XP2 declaration 0x2a50d70
    int Step();
    void Reset();
    // XP2 declaration 0x2a50de0
    GameCore::Pathfinder::WorkingNode * GetBest();
    // XP2 declaration 0x2a50eb0
    void CreateChildren(GameCore::Pathfinder::WorkingNode * node);
    // XP2 declaration 0x2a51150
    void LinkChild(GameCore::Pathfinder::WorkingNode * node, GameCore::Pathfinder::WorkingNode * check);
    // XP2 declaration 0x2a514d0
    void UpdateOpenNode(GameCore::Pathfinder::WorkingNode * node);
    // XP2 declaration 0x2a515b0
    void UpdateParents(GameCore::Pathfinder::WorkingNode * node);
    // XP2 declaration 0x2a51bf0
    void Push(GameCore::Pathfinder::WorkingNode * node);
    // XP2 declaration 0x2a51c50
    GameCore::Pathfinder::WorkingNode * Pop();
    // XP2 declaration 0x2a523f0
    int xRange(int iX);
    // XP2 declaration 0x2a523c0
    int yRange(int iY);
    // XP2 declaration 0x2a521f0
    bool isValid(int iX, int iY);
    // XP2 declaration 0x2a52510
    GameCore::FixedPoint udFunc(GameCore::Pathfinder::ACostDelegate & func, GameCore::Pathfinder::WorkingNode * param1, GameCore::Pathfinder::WorkingNode * param2, int data, const void * cb);
    // XP2 declaration 0x2a52340
    GameCore::FixedPoint udFunc(GameCore::Pathfinder::AValidDelegate & func, GameCore::Pathfinder::WorkingNode * param1, GameCore::Pathfinder::WorkingNode * param2, int data, const void * cb);
};

} // namespace GameCore::Pathfinder
