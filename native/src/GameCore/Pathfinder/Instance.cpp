#include "GameCore/Pathfinder/Instance.hpp"
#include "FixedPointT.inl"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Context/Instance.hpp"
#include "GameCore/Interfaces/ILogFile1.hpp"
#include "GameCore/Interfaces/ILoggingManager1.hpp"
#include "GameCore/Pathfinder/InitializationParameters.hpp"
#include "GameCore/Pathfinder/PackedCoord.hpp"
#include "GameCore/Pathfinder/ResultNode.hpp"
#include "GameCore/Pathfinder/ResultNodeArray.hpp"
#include "GameCore/Pathfinder/NodeVector.inl"
#include "Platform/Memory.hpp"
#include "Types/Vector.inl"
#include <climits>
#include "FixedPointT.hpp"
#include "GameCore/AI/Planning/Instance.hpp"
#include "GameCore/AI/Planning/PlotsOnly.hpp"
#include "GameCore/Formation/Movement.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/Route/Manager.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/Pathfinder/InitializationParameters.hpp"
#include "GameCore/Pathfinder/ResultNodeArray.hpp"
#include "GameCore/Pathfinder/WorkingNode.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Rules/Movement/Instance.hpp"
#include "GameCore/Rules/Players/Shared/Instance.hpp"
#include "GameCore/Unit/Operations/Fortify.hpp"
#include "RecycledIDContainer.hpp"

namespace GameCore::Pathfinder {
void PushChild(GameCore::Pathfinder::WorkingNode *, GameCore::Pathfinder::WorkingNode *);
}

namespace GameCore::Pathfinder {

// Linux XP2 RVA 0x2a50340
Instance::Instance() {
    udIsPathDest = nullptr;
    udDestValid = nullptr;
    udHeuristic = nullptr;
    udCost = nullptr;
    udValid = nullptr;
    udNotifyChild = nullptr;
    udNotifyList = nullptr;
    udNumExtraChildrenDelegate = nullptr;
    udGetExtraChildDelegate = nullptr;
    udInitializeDelegate = nullptr;
    udUninitializeDelegate = nullptr;
    m_pData = nullptr;
    m_ppaaNodes = nullptr;
    m_bIsMPCacheSafe = false;
    m_bDataChangeInvalidatesCache = false;
    m_pOpen = m_pOpenTail = m_pClosed = m_pBest = nullptr;
}

// Linux XP2 RVA 0x2a50500
Instance::~Instance() { Uninitialize(); }

} // namespace GameCore::Pathfinder

// Linux XP2 RVA 0x294abf0
GameCore::Pathfinder::WorkingNode * GameCore::Pathfinder::Instance::GetLastNode() { return m_pBest; }

// Linux XP2 RVA 0x294aac0
int GameCore::Pathfinder::Instance::GetHeight() const { return m_iRows; }

// Linux XP2 RVA 0x294aab0
int GameCore::Pathfinder::Instance::GetWidth() const { return m_iColumns; }

// Linux XP2 RVA 0x2d063e0
bool GameCore::Pathfinder::Instance::IsWrapX() const { return m_bWrapX; }

// Linux XP2 RVA 0x2d063f0
bool GameCore::Pathfinder::Instance::IsWrapY() const { return m_bWrapY; }

// Linux XP2 RVA 0x2c10d80
int GameCore::Pathfinder::Instance::GetStartX() const { return m_iXstart; }

// Linux XP2 RVA 0x2c10d90
int GameCore::Pathfinder::Instance::GetStartY() const { return m_iYstart; }

// Linux XP2 RVA 0x294ac20
int GameCore::Pathfinder::Instance::GetDestX() const { return m_iXdest; }

// Linux XP2 RVA 0x294ac30
int GameCore::Pathfinder::Instance::GetDestY() const { return m_iYdest; }

// Linux XP2 RVA 0x294a960
int GameCore::Pathfinder::Instance::GetInfo() const { return m_iInfo; }

// Linux XP2 RVA 0x294aae0
void GameCore::Pathfinder::Instance::ForceReset() { m_bForceReset = true; }

// Linux XP2 RVA 0x294add0
void GameCore::Pathfinder::Instance::SetAbort(bool value) { this->m_bAbort = value; }

// Linux XP2 RVA 0x294a930
void * GameCore::Pathfinder::Instance::GetScratchPointer1() { return m_pScratchPtr1; }

// Linux XP2 RVA 0x2949bf0
void GameCore::Pathfinder::Instance::SetScratchPointer1(void * value) { this->m_pScratchPtr1 = value; }

// Linux XP2 RVA 0x294ab80
void GameCore::Pathfinder::Instance::SetScratchPointer2(void * value) { this->m_pScratchPtr2 = value; }

// Linux XP2 RVA 0x2949c00
GameCore::Pathfinder::APointDelegate GameCore::Pathfinder::Instance::SetIsPathDestDelegate(
        GameCore::Pathfinder::APointDelegate value) {
    GameCore::Pathfinder::APointDelegate previous(udIsPathDest);
    udIsPathDest = value;
    return previous;
}

// Linux XP2 RVA 0x2949c60
GameCore::Pathfinder::AValidDelegate GameCore::Pathfinder::Instance::SetValidDelegate(
        GameCore::Pathfinder::AValidDelegate value) {
    GameCore::Pathfinder::AValidDelegate previous(udValid);
    udValid = value;
    return previous;
}

// Linux XP2 RVA 0x2949ca0
GameCore::Pathfinder::ANotifyListDelegate GameCore::Pathfinder::Instance::SetNotifyListDelegate(
        GameCore::Pathfinder::ANotifyListDelegate value) {
    GameCore::Pathfinder::ANotifyListDelegate previous(udNotifyList);
    udNotifyList = value;
    return previous;
}

// Linux XP2 RVA 0x2949ee0
GameCore::Pathfinder::ANotifyChildDelegate GameCore::Pathfinder::Instance::SetNotifyChildDelegate(
        GameCore::Pathfinder::ANotifyChildDelegate value) {
    GameCore::Pathfinder::ANotifyChildDelegate previous(udNotifyChild);
    udNotifyChild = value;
    return previous;
}

// Linux XP2 RVA 0x294a080
GameCore::Pathfinder::APointDelegate GameCore::Pathfinder::Instance::SetDestValidDelegate(
        GameCore::Pathfinder::APointDelegate value) {
    GameCore::Pathfinder::APointDelegate previous(udDestValid);
    udDestValid = value;
    return previous;
}

// Linux XP2 RVA 0x294a0d0
GameCore::Pathfinder::ABeginDelegate GameCore::Pathfinder::Instance::GetInitializeDelegate() {
    return udInitializeDelegate;
}

// Linux XP2 RVA 0x294a0f0
GameCore::Pathfinder::ABeginDelegate GameCore::Pathfinder::Instance::SetInitializeDelegate(
        GameCore::Pathfinder::ABeginDelegate value) {
    GameCore::Pathfinder::ABeginDelegate previous(udInitializeDelegate);
    udInitializeDelegate = value;
    return previous;
}

// Linux XP2 RVA 0x294a1e0
GameCore::Pathfinder::AHeuristicDelegate GameCore::Pathfinder::Instance::SetHeuristicDelegate(
        GameCore::Pathfinder::AHeuristicDelegate value) {
    GameCore::Pathfinder::AHeuristicDelegate previous(udHeuristic);
    udHeuristic = value;
    return previous;
}

// Linux XP2 RVA 0x294a950
void * GameCore::Pathfinder::Instance::GetScratchBuffer() {
    return m_ScratchBuffer;
}

// Linux XP2 RVA 0x294aad0
void GameCore::Pathfinder::Instance::SetWrap(bool x, bool y) {
    m_bWrapX = x;
    m_bWrapY = y;
}

// Linux XP2 RVA 0x294ae00
bool GameCore::Pathfinder::Instance::IsPathDest(int x, int y) {
    if (udIsPathDest) {
        if (udIsPathDest(x, y, m_pData, this)) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2a50590
void GameCore::Pathfinder::Instance::Uninitialize() {
    if (m_ppaaNodes) {
        for (int x = 0; x < m_iColumns; ++x) {
            Platform::FreeAligned(m_ppaaNodes[x]);
        }
        Platform::FreeAligned(m_ppaaNodes);
        m_ppaaNodes = nullptr;
    }
    if (GameCore::Context::Globals::GetLogging()) {
        auto * log = GameCore::Context::Globals::GetLogging()->GetLogFile(0x2a318542);
        if (log && m_kStack.capacity() >= 17) {
            log->Message("Pathfinder max stack size = %d", static_cast<int>(m_kStack.capacity()));
        }
    }
}

// Linux XP2 RVA 0x2a50650
void GameCore::Pathfinder::Instance::Initialize(
        const GameCore::Pathfinder::InitializationParameters & params) {
    Uninitialize();
    udIsPathDest = params.IsPathDestDelegate;
    udDestValid = params.DestValidDelegate;
    udHeuristic = params.HeuristicDelegate;
    udCost = params.CostDelegate;
    udValid = params.ValidDelegate;
    udNotifyChild = params.NotifyChildDelegate;
    udNotifyList = params.NotifyListDelegate;
    udNumExtraChildrenDelegate = params.NumExtraChildrenDelegate;
    udGetExtraChildDelegate = params.GetExtraChildDelegate;
    udInitializeDelegate = params.InitializeDelegate;
    udUninitializeDelegate = params.UninitializeDelegate;
    m_pData = params.pData;
    m_iColumns = params.iColumns;
    m_iRows = params.iRows;
    m_iXstart = m_iYstart = m_iXdest = m_iYdest = -1;
    m_iInfo = 0;
    m_bWrapX = params.bWrapX;
    m_bWrapY = params.bWrapY;
    m_bForceReset = false;
    m_bAbort = false;
    m_pOpen = m_pOpenTail = m_pClosed = m_pBest = nullptr;
    m_kStack.reserve(16);
    const char * file = "../../Public/Mac/../../../Civ6/Src/GameCore/Core/Common/Pathfinder_Instance.cpp";
    const std::size_t pointerBytes = static_cast<std::size_t>(m_iColumns) * sizeof(WorkingNode *);
    const std::size_t rowBytes = static_cast<std::size_t>(m_iRows) * sizeof(WorkingNode);
    m_ppaaNodes = static_cast<WorkingNode **>(Platform::MallocAligned(pointerBytes, 64, file, 0xc5, 0x33, 0));
    for (int x = 0; x < m_iColumns; ++x) {
        m_ppaaNodes[x] = static_cast<WorkingNode *>(Platform::MallocAligned(rowBytes, 64, file, 0xc8, 0x33, 0));
        for (int y = 0; y < m_iRows; ++y) {
            new (m_ppaaNodes[x] + y) WorkingNode();
            m_ppaaNodes[x][y].m_iX = static_cast<short>(x);
            m_ppaaNodes[x][y].m_iY = static_cast<short>(y);
        }
    }
    const int iRows = m_iRows;
    if (iRows) {
      const int iColumns = m_iColumns;
      if (iColumns) {
        if (auto * log = GameCore::Context::Globals::GetLogging()->GetLogFile(0x2a318542)) {
            log->Message("Pathfinder Allocation, rows %d, columns %d, column buffer %d, row buffer %d, total %d",
                         m_iRows, m_iColumns, static_cast<int>(pointerBytes), static_cast<int>(rowBytes),
                         static_cast<int>(static_cast<std::size_t>(m_iColumns) * rowBytes));
        }
      }
    }
}

// Linux XP2 RVA 0x2a50910
void GameCore::Pathfinder::Instance::GetLock() { m_kLock.Enter(); }

// Linux XP2 RVA 0x2a50920
bool GameCore::Pathfinder::Instance::TryLock() { return m_kLock.Try(); }

// Linux XP2 RVA 0x2a50930
void GameCore::Pathfinder::Instance::ReleaseLock() { m_kLock.Leave(); }

// Linux XP2 RVA 0x2a50940
bool GameCore::Pathfinder::Instance::GeneratePath(int startX, int startY, int destX, int destY,
                                                   int info, bool reuse) {
    GameCore::Context::Globals::GetContext()->GetConfiguration();
    if (m_bForceReset || startX != m_iXstart || startY != m_iYstart || info != m_iInfo) reuse = false;
    m_iXdest = destX;
    m_iYdest = destY;
    m_iXstart = startX;
    m_iYstart = startY;
    m_iInfo = info;
    if (udInitializeDelegate) udInitializeDelegate(m_pData, this);
    if (!isValid(startX, startY)) {
        if (udUninitializeDelegate) udUninitializeDelegate(m_pData, this);
        return false;
    }
    if (!reuse) {
        while (m_pOpen) {
            WorkingNode * node = m_pOpen->m_pNext;
            m_pOpen->Clear();
            m_pOpen = node;
        }
        while (m_pClosed) {
            WorkingNode * node = m_pClosed->m_pNext;
            m_pClosed->Clear();
            m_pClosed = node;
        }
        for (int x = 0; x < m_iColumns; ++x) {
            for (int y = 0; y < m_iRows; ++y) m_ppaaNodes[x][y].m_kCostCacheData.bInitialized = false;
        }
        m_pBest = nullptr;
        m_kStack.clear();
        m_bForceReset = false;
        m_bAbort = false;
        WorkingNode * root = &m_ppaaNodes[startX][startY];
        root->Clear();
        if (udHeuristic == 0) {
            root->m_iHeuristicCost = 0;
            root->m_xTotalCost = root->m_xKnownCost;
        } else {
            root->m_iHeuristicCost = udHeuristic(startX, startY, destX, destY, GameCore::FixedPoint(-1));
            root->m_xTotalCost = root->m_xKnownCost.AddClamped(GameCore::FixedPoint(root->m_iHeuristicCost), nullptr);
        }
        m_pOpen = m_pOpenTail = root;
        root->m_eListType = ListType::CVASTARLIST_OPEN;
        udFunc(udNotifyList, nullptr, root, 1, m_pData);
        udFunc(udValid, nullptr, root, 0, m_pData);
        udFunc(udNotifyChild, nullptr, root, 0, m_pData);
    }
    if (udDestValid && !udDestValid(destX, destY, m_pData, this)) {
        if (udUninitializeDelegate) udUninitializeDelegate(m_pData, this);
        return false;
    }
    if (isValid(m_iXdest, m_iYdest) && m_ppaaNodes[m_iXdest][m_iYdest].m_eListType == ListType::CVASTARLIST_CLOSED) {
        m_pBest = &m_ppaaNodes[m_iXdest][m_iYdest];
        if (udUninitializeDelegate) udUninitializeDelegate(m_pData, this);
        return true;
    }
    int result;
    do { result = Step(); } while (result == 0);
    if (udUninitializeDelegate) udUninitializeDelegate(m_pData, this);
    return result != -1;
}

// Linux XP2 RVA 0x2a50d70
int GameCore::Pathfinder::Instance::Step() {
    m_pBest = GetBest();
    if (m_pBest) {
        CreateChildren(m_pBest);
        if (m_bAbort) m_pBest = nullptr;
    }
    return m_pBest ? IsPathDest(m_pBest->m_iX, m_pBest->m_iY) : -1;
}

// Linux XP2 RVA 0x2a50de0
GameCore::Pathfinder::WorkingNode * GameCore::Pathfinder::Instance::GetBest() {
    WorkingNode * node = m_pOpen;
    if (!node) return nullptr;
    m_pOpen = node->m_pNext;
    if (m_pOpen) m_pOpen->m_pPrev = nullptr;
    else m_pOpenTail = nullptr;
    udFunc(udNotifyList, nullptr, node, 2, m_pData);
    node->m_eListType = ListType::CVASTARLIST_CLOSED;
    node->m_pNext = m_pClosed;
    if (m_pClosed) m_pClosed->m_pPrev = node;
    m_pClosed = node;
    udFunc(udNotifyList, nullptr, node, 3, m_pData);
    return node;
}

// Linux XP2 RVA 0x2a50eb0
void GameCore::Pathfinder::Instance::CreateChildren(WorkingNode * node) {
    static const int s_InstanceChildHexX[6] = {0, 1, 1, 0, -1, -1};
    static const int s_InstanceChildHexY[6] = {1, 0, -1, -1, 0, 1};
    {
        int nodeY = node->m_iY;
        int nodeX = node->m_iX;
        int range;
        if (nodeY < 0) {
            range = (nodeY - 1) >> 1;
            nodeX -= range;
        } else {
            range = nodeY >> 1;
            nodeX -= range;
        }
        for (int i = 1; i <= 6; ++i) {
            int x = nodeX + s_InstanceChildHexX[i - 1];
            int y = yRange(nodeY + s_InstanceChildHexY[i - 1]);
            if (y < 0) {
                range = (y - 1) >> 1;
                x += range;
            } else {
                range = y >> 1;
                x += range;
            }
            x = xRange(x);
            if (isValid(x, y)) {
                WorkingNode * check = &m_ppaaNodes[x][y];
                if (udFunc(udValid, node, check, 0, m_pData) > GameCore::FixedPoint(0)) {
                    LinkChild(node, check);
                }
            }
            if (m_bAbort) return;
        }
    }
    if (udNumExtraChildrenDelegate && udGetExtraChildDelegate) {
        if (m_bAbort) return;
        const int iExtraChildren = udNumExtraChildrenDelegate(node, this);
        for (int i = 0; i < iExtraChildren; ++i) {
            int childX;
            int childY;
            if (udGetExtraChildDelegate(node, i, childX, childY, this) && isValid(childX, childY)) {
                WorkingNode * check = &m_ppaaNodes[childX][childY];
                if (udFunc(udValid, node, check, 0, m_pData) > GameCore::FixedPoint(0)) {
                    LinkChild(node, check);
                }
            }
            if (m_bAbort) return;
        }
    }
}

// Linux XP2 RVA 0x2a51150
void GameCore::Pathfinder::Instance::LinkChild(WorkingNode * parent, WorkingNode * child) {
    GameCore::FixedPoint known;
    bool overflow = false;
    const GameCore::FixedPoint cost = udFunc(udCost, parent, child, 0, m_pData);
    known = parent->m_xKnownCost.AddClamped(cost, &overflow);
    udFunc(udNotifyChild, parent, child, 5, m_pData);
    const ListType status = child->m_eListType;
    if (status == ListType::CVASTARLIST_CLOSED) {
        PushChild(parent, child);
        if (known < child->m_xKnownCost) {
            child->m_pParent = parent;
            child->m_xKnownCost = known;
            child->m_xTotalCost = known.AddClamped(GameCore::FixedPoint(child->m_iHeuristicCost), nullptr);
            udFunc(udNotifyChild, parent, child, 2, m_pData);
            UpdateParents(child);
        }
        return;
    }
    if (status == ListType::CVASTARLIST_OPEN) {
        PushChild(parent, child);
        if (known < child->m_xKnownCost) {
            child->m_pParent = parent;
            child->m_xKnownCost = known;
            child->m_xTotalCost = known.AddClamped(GameCore::FixedPoint(child->m_iHeuristicCost), nullptr);
            UpdateOpenNode(child);
            udFunc(udNotifyChild, parent, child, 1, m_pData);
        }
        return;
    }
    child->m_pParent = parent;
    child->m_xKnownCost = known;
    if (udHeuristic == 0) {
        child->m_iHeuristicCost = 0;
    } else {
            const GameCore::FixedPoint hexCost = known - parent->m_xKnownCost;
        child->m_iHeuristicCost = udHeuristic(child->m_iX, child->m_iY, m_iXdest, m_iYdest,
                                                  hexCost);
    }
    child->m_xTotalCost = known.AddClamped(GameCore::FixedPoint(child->m_iHeuristicCost), nullptr);
    udFunc(udNotifyChild, parent, child, 4, m_pData);
    AddToOpen(child);
    PushChild(parent, child);
}

// Linux XP2 RVA 0x2a51490
void GameCore::Pathfinder::PushChild(GameCore::Pathfinder::WorkingNode * parent,
                                     GameCore::Pathfinder::WorkingNode * child) {
    parent->m_apChildren.push_back(GameCore::Pathfinder::PackedCoord(
            static_cast<unsigned int>(child->m_iX), static_cast<unsigned int>(child->m_iY)));
}

// Linux XP2 RVA 0x2a514d0
void GameCore::Pathfinder::Instance::UpdateOpenNode(WorkingNode * node) {
    WorkingNode * temp = node->m_pPrev;
    if (!temp || !(node->m_xTotalCost < temp->m_xTotalCost)) return;
    temp->m_pNext = node->m_pNext;
    if (node->m_pNext) node->m_pNext->m_pPrev = node->m_pPrev;
    else m_pOpenTail = node->m_pPrev;
    while (temp->m_pPrev && node->m_xTotalCost < temp->m_pPrev->m_xTotalCost) {
        temp = temp->m_pPrev;
    }
    node->m_pPrev = temp;
    node->m_pNext = temp->m_pNext;
    if (temp->m_pNext) temp->m_pNext->m_pPrev = node;
    else m_pOpenTail = node;
    temp->m_pNext = node;
}

// Linux XP2 RVA 0x2a515b0
void GameCore::Pathfinder::Instance::UpdateParents(WorkingNode * node) {
    WorkingNode * parent = node;
    GameCore::FixedPoint xKnownCost;
    while (parent) {
        const int iNumChildren = static_cast<int>(parent->m_apChildren.size());
        for (int i = 0; i < iNumChildren; ++i) {
            const GameCore::PlotCoord kidCoord = parent->m_apChildren[i].GetCoord();
            WorkingNode * kid = &m_ppaaNodes[kidCoord.x][kidCoord.y];
            xKnownCost = parent->m_xKnownCost.AddClamped(udFunc(udCost, parent, kid, 0, m_pData), nullptr);
            if (xKnownCost < kid->m_xKnownCost && parent->m_pParent != kid) {
                kid->m_xKnownCost = xKnownCost;
                kid->m_xTotalCost = xKnownCost.AddClamped(GameCore::FixedPoint(kid->m_iHeuristicCost), nullptr);
                kid->m_pParent = parent;
                if (kid->m_eListType == ListType::CVASTARLIST_OPEN) UpdateOpenNode(kid);
                udFunc(udNotifyChild, parent, kid, 3, m_pData);
                Push(kid);
            }
        }
        parent = Pop();
    }
}

// Linux XP2 RVA 0x2a517c0
void GameCore::Pathfinder::Instance::AddToOpen(WorkingNode * node) {
    node->m_eListType = ListType::CVASTARLIST_OPEN;
    WorkingNode * position = m_pOpen;
    if (!position) {
        m_pOpen = m_pOpenTail = node;
        node->m_pPrev = node->m_pNext = nullptr;
        udFunc(udNotifyList, nullptr, node, 1, m_pData);
        return;
    }
    if (node->m_xTotalCost < m_pOpen->m_xTotalCost ||
            (node->m_xTotalCost == m_pOpen->m_xTotalCost && node->m_xKnownCost < m_pOpen->m_xKnownCost)) {
        node->m_pNext = m_pOpen;
        node->m_pPrev = nullptr;
        m_pOpen->m_pPrev = node;
        m_pOpen = node;
        udFunc(udNotifyList, node->m_pNext, node, 1, m_pData);
        return;
    }
    if (node->m_xTotalCost > m_pOpenTail->m_xTotalCost ||
            (node->m_xTotalCost == m_pOpenTail->m_xTotalCost && node->m_xKnownCost > m_pOpenTail->m_xKnownCost)) {
        node->m_pPrev = m_pOpenTail;
        node->m_pNext = nullptr;
        m_pOpenTail->m_pNext = node;
        m_pOpenTail = node;
        udFunc(udNotifyList, node->m_pPrev, node, 0, m_pData);
        return;
    }
    const float distanceToTail = std::fabs((m_pOpenTail->m_xTotalCost - node->m_xTotalCost).AsFloat());
    const float distanceToOpen = std::fabs((m_pOpen->m_xTotalCost - node->m_xTotalCost).AsFloat());
    if (distanceToOpen > distanceToTail) {
        position = nullptr;
        while (position != m_pOpen) {
            WorkingNode * previous = position ? position->m_pPrev : m_pOpenTail;
            if (!(node->m_xTotalCost < previous->m_xTotalCost ||
                    (node->m_xTotalCost == previous->m_xTotalCost && node->m_xKnownCost < previous->m_xKnownCost))) break;
            position = previous;
        }
        if (position) {
            node->m_pPrev = position->m_pPrev;
            node->m_pNext = position;
            if (position->m_pPrev) position->m_pPrev->m_pNext = node;
            else m_pOpen = node;
            position->m_pPrev = node;
        } else {
            node->m_pPrev = m_pOpenTail;
            node->m_pNext = nullptr;
            m_pOpenTail->m_pNext = node;
            m_pOpenTail = node;
        }
        udFunc(udNotifyList, node->m_pPrev, node, node->m_pPrev ? 0 : 1, m_pData);
    } else {
        position = m_pOpen;
        WorkingNode * previous = nullptr;
        while (position && (node->m_xTotalCost > position->m_xTotalCost ||
                (node->m_xTotalCost == position->m_xTotalCost && node->m_xKnownCost > position->m_xKnownCost))) {
            previous = position;
            position = position->m_pNext;
        }
        if (position) {
            node->m_pPrev = previous;
            node->m_pNext = position;
            if (previous) previous->m_pNext = node;
            else m_pOpen = node;
            position->m_pPrev = node;
        } else {
            node->m_pPrev = m_pOpenTail;
            node->m_pNext = nullptr;
            m_pOpenTail->m_pNext = node;
            m_pOpenTail = node;
        }
        udFunc(udNotifyList, node->m_pPrev ? node->m_pPrev : node->m_pNext, node,
               node->m_pPrev == nullptr ? 1 : 0, m_pData);
    }
}

// Linux XP2 RVA 0x2a51bf0
void GameCore::Pathfinder::Instance::Push(WorkingNode * node) {
    WorkingNode ** it = m_kStack.begin();
    WorkingNode ** end = m_kStack.end();
    while (it != end) {
        if (*it == node) return;
        ++it;
    }
    m_kStack.push_back(node);
}

// Linux XP2 RVA 0x2a51c50
GameCore::Pathfinder::WorkingNode * GameCore::Pathfinder::Instance::Pop() {
    if (m_kStack.empty()) return nullptr;
    WorkingNode * node = m_kStack.back();
    m_kStack.pop_back();
    return node;
}

// Linux XP2 RVA 0x2a51c90
void GameCore::Pathfinder::Instance::CopyPath(const GameCore::Pathfinder::WorkingNode * endNode,
                                               GameCore::Pathfinder::ResultNodeArray & path) {
    if (!endNode) {
        path.resize(0);
        return;
    }
    unsigned int uiNodeCount = 0;
    const GameCore::Pathfinder::WorkingNode * pkNode = endNode;
    while (pkNode) {
        pkNode = pkNode->m_pParent;
        ++uiNodeCount;
    }
    path.resize(uiNodeCount);
    path[0] = *endNode;
    pkNode = endNode->m_pParent;
    unsigned int uiIndex = 1;
    while (pkNode) {
        path[uiIndex++] = *pkNode;
        pkNode = pkNode->m_pParent;
    }
}

// Linux XP2 RVA 0x2a51d30
int GameCore::Pathfinder::Instance::GetPathTurns(const GameCore::Pathfinder::WorkingNode * endNode) {
    return endNode ? endNode->m_iData2 : INT_MAX;
}

// Linux XP2 RVA 0x2a521f0
bool GameCore::Pathfinder::Instance::isValid(int x, int y) {
    return x >= 0 && y >= 0 && x < m_iColumns && y < m_iRows;
}

// Linux XP2 RVA 0x2a52340
GameCore::FixedPoint GameCore::Pathfinder::Instance::udFunc(
        GameCore::Pathfinder::AValidDelegate & func, GameCore::Pathfinder::WorkingNode * parent,
        GameCore::Pathfinder::WorkingNode * child, int data, const void * cb) {
    const int result = func.empty() ? 1 : func(parent, child, data, cb, this);
    return GameCore::FixedPoint(result);
}

// Linux XP2 RVA 0x2a523c0
int GameCore::Pathfinder::Instance::yRange(int y) {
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

// Linux XP2 RVA 0x2a523f0
int GameCore::Pathfinder::Instance::xRange(int x) {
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

// Linux XP2 RVA 0x2a52510
GameCore::FixedPoint GameCore::Pathfinder::Instance::udFunc(
        GameCore::Pathfinder::ACostDelegate & func, GameCore::Pathfinder::WorkingNode * parent,
        GameCore::Pathfinder::WorkingNode * child, int data, const void * cb) {
    if (!func.empty()) return func(parent, child, data, cb, this);
    return GameCore::FixedPoint(1);
}

// Linux XP2 RVA 0x2a545e0
void GameCore::Pathfinder::Instance::SetData(const void * data) {
    if (m_bDataChangeInvalidatesCache && m_pData != data) m_bForceReset = true;
    m_pData = data;
}
