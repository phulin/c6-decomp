#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Pathfinder { class Instance; }

#include "CivTech/Libs/Types/Types_FastDelegate.h"

namespace GameCore::Pathfinder {

using APointDelegate = fastdelegate::FastDelegate4<int, int, const void *, GameCore::Pathfinder::Instance *, int>;

} // namespace GameCore::Pathfinder

#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"

namespace GameCore::Pathfinder {

using AHeuristicDelegate = fastdelegate::FastDelegate5<int, int, int, int, FixedPointT<8>, int>;

} // namespace GameCore::Pathfinder

namespace GameCore::Pathfinder { class Instance; }
namespace GameCore::Pathfinder { class WorkingNode; }

namespace GameCore::Pathfinder {

using ACostDelegate = fastdelegate::FastDelegate5<GameCore::Pathfinder::WorkingNode *, GameCore::Pathfinder::WorkingNode *, int, const void *, GameCore::Pathfinder::Instance *, FixedPointT<8> >;

} // namespace GameCore::Pathfinder

namespace GameCore::Pathfinder { class Instance; }
namespace GameCore::Pathfinder { class WorkingNode; }

namespace GameCore::Pathfinder {

using AValidDelegate = fastdelegate::FastDelegate5<GameCore::Pathfinder::WorkingNode *, GameCore::Pathfinder::WorkingNode *, int, const void *, GameCore::Pathfinder::Instance *, int>;

} // namespace GameCore::Pathfinder

namespace GameCore::Pathfinder { class Instance; }
namespace GameCore::Pathfinder { class WorkingNode; }

namespace GameCore::Pathfinder {

using ANotifyChildDelegate = fastdelegate::FastDelegate5<GameCore::Pathfinder::WorkingNode *, GameCore::Pathfinder::WorkingNode *, int, const void *, GameCore::Pathfinder::Instance *, int>;

} // namespace GameCore::Pathfinder

namespace GameCore::Pathfinder { class Instance; }
namespace GameCore::Pathfinder { class WorkingNode; }

namespace GameCore::Pathfinder {

using ANotifyListDelegate = fastdelegate::FastDelegate5<GameCore::Pathfinder::WorkingNode *, GameCore::Pathfinder::WorkingNode *, int, const void *, GameCore::Pathfinder::Instance *, int>;

} // namespace GameCore::Pathfinder

namespace GameCore::Pathfinder { class Instance; }
namespace GameCore::Pathfinder { class WorkingNode; }

namespace GameCore::Pathfinder {

using ANumExtraChildrenDelegate = fastdelegate::FastDelegate2<GameCore::Pathfinder::WorkingNode *, GameCore::Pathfinder::Instance *, int>;

} // namespace GameCore::Pathfinder

namespace GameCore::Pathfinder { class Instance; }
namespace GameCore::Pathfinder { class WorkingNode; }

namespace GameCore::Pathfinder {

using AGetExtraChildDelegate = fastdelegate::FastDelegate5<GameCore::Pathfinder::WorkingNode *, int, int &, int &, GameCore::Pathfinder::Instance *, int>;

} // namespace GameCore::Pathfinder

namespace GameCore::Pathfinder { class Instance; }

namespace GameCore::Pathfinder {

using ABeginDelegate = fastdelegate::FastDelegate2<const void *, GameCore::Pathfinder::Instance *, void>;

} // namespace GameCore::Pathfinder

namespace GameCore::Pathfinder { class Instance; }

namespace GameCore::Pathfinder {

using AEndDelegate = fastdelegate::FastDelegate2<const void *, GameCore::Pathfinder::Instance *, void>;

} // namespace GameCore::Pathfinder

namespace GameCore::Map { class Instance; }

namespace GameCore::Pathfinder {

class InitializationParameters {
public:
    int iColumns;
    int iRows;
    bool bWrapX;
    bool bWrapY;
    GameCore::Pathfinder::APointDelegate IsPathDestDelegate;
    GameCore::Pathfinder::APointDelegate DestValidDelegate;
    GameCore::Pathfinder::AHeuristicDelegate HeuristicDelegate;
    GameCore::Pathfinder::ACostDelegate CostDelegate;
    GameCore::Pathfinder::AValidDelegate ValidDelegate;
    GameCore::Pathfinder::ANotifyChildDelegate NotifyChildDelegate;
    GameCore::Pathfinder::ANotifyListDelegate NotifyListDelegate;
    GameCore::Pathfinder::ANumExtraChildrenDelegate NumExtraChildrenDelegate;
    GameCore::Pathfinder::AGetExtraChildDelegate GetExtraChildDelegate;
    GameCore::Pathfinder::ABeginDelegate InitializeDelegate;
    GameCore::Pathfinder::AEndDelegate UninitializeDelegate;
    const void * pData;
    // XP2 declaration 0x2a501b0
    InitializationParameters();
    // XP2 declaration 0x2a50260
    InitializationParameters(const GameCore::Map::Instance * pkMap);
};

} // namespace GameCore::Pathfinder

namespace GameCore::Pathfinder { class InitializationParameters; }
namespace GameCore::Pathfinder { class ResultNodeArray; }
namespace GameCore::Pathfinder { class WorkingNode; }

#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"

#include "CivTech/Libs/Platform/Windows/Platform_CriticalSection.h"
#include "CivTech/Libs/Types/Types_Vector.h"

namespace GameCore::Pathfinder {

class Instance {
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
    alignas(16) char m_ScratchBuffer[512];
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

#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
namespace GameCore::Pathfinder {
inline InitializationParameters::InitializationParameters(
        const GameCore::Map::Instance * pkMap)
    : iColumns(0),
      iRows(0),
      bWrapX(false),
      bWrapY(false),
      IsPathDestDelegate(nullptr),
      DestValidDelegate(nullptr),
      HeuristicDelegate(nullptr),
      CostDelegate(nullptr),
      ValidDelegate(nullptr),
      NotifyChildDelegate(nullptr),
      NotifyListDelegate(nullptr),
      NumExtraChildrenDelegate(nullptr),
      GetExtraChildDelegate(nullptr),
      InitializeDelegate(nullptr),
      UninitializeDelegate(nullptr),
      pData(nullptr) {
    iColumns = pkMap->GetGridWidth();
    iRows = pkMap->GetGridHeight();
    bWrapX = pkMap->IsWrapX();
    bWrapY = pkMap->IsWrapY();
}
}

#include "Civ6/Src/GameCore/XP2/Common/AI/UnitPlanning_Manager.h"
inline GameCore::Pathfinder::WorkingNode * GameCore::Pathfinder::Instance::GetLastNode() { return m_pBest; }
inline int GameCore::Pathfinder::Instance::GetHeight() const { return m_iRows; }
inline int GameCore::Pathfinder::Instance::GetWidth() const { return m_iColumns; }
inline bool GameCore::Pathfinder::Instance::IsWrapX() const { return m_bWrapX; }
inline bool GameCore::Pathfinder::Instance::IsWrapY() const { return m_bWrapY; }
inline int GameCore::Pathfinder::Instance::GetStartX() const { return m_iXstart; }
inline int GameCore::Pathfinder::Instance::GetStartY() const { return m_iYstart; }
inline int GameCore::Pathfinder::Instance::GetDestX() const { return m_iXdest; }
inline int GameCore::Pathfinder::Instance::GetDestY() const { return m_iYdest; }
inline int GameCore::Pathfinder::Instance::GetInfo() const { return m_iInfo; }
inline void GameCore::Pathfinder::Instance::ForceReset() { m_bForceReset = true; }
inline void GameCore::Pathfinder::Instance::SetAbort(bool value) { this->m_bAbort = value; }
inline void * GameCore::Pathfinder::Instance::GetScratchPointer1() { return m_pScratchPtr1; }
inline GameCore::Pathfinder::APointDelegate GameCore::Pathfinder::Instance::SetIsPathDestDelegate(
        GameCore::Pathfinder::APointDelegate value) {
    GameCore::Pathfinder::APointDelegate previous(udIsPathDest);
    udIsPathDest = value;
    return previous;
}
inline GameCore::Pathfinder::AValidDelegate GameCore::Pathfinder::Instance::SetValidDelegate(
        GameCore::Pathfinder::AValidDelegate value) {
    GameCore::Pathfinder::AValidDelegate previous(udValid);
    udValid = value;
    return previous;
}
inline GameCore::Pathfinder::ANotifyListDelegate GameCore::Pathfinder::Instance::SetNotifyListDelegate(
        GameCore::Pathfinder::ANotifyListDelegate value) {
    GameCore::Pathfinder::ANotifyListDelegate previous(udNotifyList);
    udNotifyList = value;
    return previous;
}
inline GameCore::Pathfinder::ANotifyChildDelegate GameCore::Pathfinder::Instance::SetNotifyChildDelegate(
        GameCore::Pathfinder::ANotifyChildDelegate value) {
    GameCore::Pathfinder::ANotifyChildDelegate previous(udNotifyChild);
    udNotifyChild = value;
    return previous;
}
inline GameCore::Pathfinder::APointDelegate GameCore::Pathfinder::Instance::SetDestValidDelegate(
        GameCore::Pathfinder::APointDelegate value) {
    GameCore::Pathfinder::APointDelegate previous(udDestValid);
    udDestValid = value;
    return previous;
}
inline GameCore::Pathfinder::ABeginDelegate GameCore::Pathfinder::Instance::GetInitializeDelegate() {
    return udInitializeDelegate;
}
inline GameCore::Pathfinder::ABeginDelegate GameCore::Pathfinder::Instance::SetInitializeDelegate(
        GameCore::Pathfinder::ABeginDelegate value) {
    GameCore::Pathfinder::ABeginDelegate previous(udInitializeDelegate);
    udInitializeDelegate = value;
    return previous;
}
inline GameCore::Pathfinder::AHeuristicDelegate GameCore::Pathfinder::Instance::SetHeuristicDelegate(
        GameCore::Pathfinder::AHeuristicDelegate value) {
    GameCore::Pathfinder::AHeuristicDelegate previous(udHeuristic);
    udHeuristic = value;
    return previous;
}
inline void * GameCore::Pathfinder::Instance::GetScratchBuffer() {
    return m_ScratchBuffer;
}
inline void GameCore::Pathfinder::Instance::SetWrap(bool x, bool y) {
    m_bWrapX = x;
    m_bWrapY = y;
}
inline bool GameCore::Pathfinder::Instance::IsPathDest(int x, int y) {
    if (udIsPathDest) {
        if (udIsPathDest(x, y, m_pData, this)) return true;
    }
    return false;
}
inline void GameCore::Pathfinder::Instance::SetData(const void * data) {
    if (m_bDataChangeInvalidatesCache && m_pData != data) m_bForceReset = true;
    m_pData = data;
}

inline GameCore::FixedPoint GameCore::Pathfinder::Instance::udFunc(
        GameCore::Pathfinder::AValidDelegate & func, GameCore::Pathfinder::WorkingNode * parent,
        GameCore::Pathfinder::WorkingNode * child, int data, const void * cb) {
    const int result = func.empty() ? 1 : func(parent, child, data, cb, this);
    return GameCore::FixedPoint(result);
}
inline GameCore::FixedPoint GameCore::Pathfinder::Instance::udFunc(
        GameCore::Pathfinder::ACostDelegate & func, GameCore::Pathfinder::WorkingNode * parent,
        GameCore::Pathfinder::WorkingNode * child, int data, const void * cb) {
    if (!func.empty()) return func(parent, child, data, cb, this);
    return GameCore::FixedPoint(1);
}

namespace GameCore::Pathfinder {

// Linux XP2 RVA 0x2949bf0
inline void Instance::SetScratchPointer1(void * value) { m_pScratchPtr1 = value; }

// Linux XP2 RVA 0x294ab80
inline void Instance::SetScratchPointer2(void * value) { m_pScratchPtr2 = value; }

} // namespace GameCore::Pathfinder

// Linux XP2 RVA 0x2a523f0
inline int GameCore::Pathfinder::Instance::xRange(int x) {
    if (m_bWrapX) {
        if (x < 0) {
            x %= m_iColumns;
            x += m_iColumns;
        } else if (x >= m_iColumns) {
            x %= m_iColumns;
        }
    }
    return x;
}

// Linux XP2 RVA 0x2a523c0
inline int GameCore::Pathfinder::Instance::yRange(int y) {
    if (m_bWrapY) {
        if (y < 0) {
            y %= m_iRows;
            y += m_iRows;
        } else if (y >= m_iRows) {
            y %= m_iRows;
        }
    }
    return y;
}

// Linux XP2 RVA 0x2a521f0
inline bool GameCore::Pathfinder::Instance::isValid(int x, int y) {
    if (x < 0 || x >= m_iColumns || y < 0 || y >= m_iRows) return false;
    return true;
}
