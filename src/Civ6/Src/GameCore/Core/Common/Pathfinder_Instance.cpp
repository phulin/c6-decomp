#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate2.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate4.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate5.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/MapChanges.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.parts/CoreComponentContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstanceIsPlot.inl"
#include "Reconstruction/src/GameCore/Map/PlotIndex.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstancePlotXY.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/ContinentAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/GeographyAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/FeatureAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/LandmassAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/RiverAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/ImprovementOwner.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/TerrainAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/UnitCount.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/RouteType.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.parts/UnitContainer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/StaticHeapAllocator.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate1.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_Array.parts/ArrayWrapper.inl"
#include "CivTech/Libs/Types/Types_BlockAllocator.parts/BlockAllocator.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Default.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/DefaultInline.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorLifetime.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/Types/Types_Pair.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "Reconstruction/auto/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchiveHeader.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Instance.parts/InitializationParameters.auto.inl"

namespace GameCore::Pathfinder {

// Linux XP2 RVA 0x2a501b0
InitializationParameters::InitializationParameters()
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
      pData(nullptr) {}

} // namespace GameCore::Pathfinder

#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Instance.parts/Coordinates.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.h"
#include "Reconstruction/inc/GameCore/Interfaces/ILogFile1.hpp"
#include "Reconstruction/inc/GameCore/Interfaces/ILoggingManager1.hpp"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.h"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_NodeVector.inl"
#include "Reconstruction/src/Platform/Memory.hpp"
#include <climits>
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitPlanning_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Movement.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Route_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Movement.h"
#include "Civ6/Src/GameCore/Shared/Base/Rules_Player_Shared.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_Fortify.h"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantMap.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitPlanning_Manager.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/GameValues.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/PlayerAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/MapAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.parts/PlayerID.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Parameters.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Configuration.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EngineUtilityAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Logging.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EditGame.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/ScriptSystem.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Movement.parts/MovementAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/Route_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_SparseAttributeTable.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Instance.parts/ScratchPointers.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/DiplomacyPlayerAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/Diplomacy.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/GrievanceDecay.inl"
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.parts/BaseHandler.inl"
#include "CivTech/Libs/FileSystem/Common/Path_Buffer.inl"
#include "CivTech/Libs/Platform/Common/Platform_Atomics.inl"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.inl"
#include "CivTech/Libs/String/Common/String_Palette.inl"
#include "CivTech/Libs/Types/Types_List.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitPlanning_Manager.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitPlanning_Manager.parts/PlotsOnly.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Map.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Globals.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Movement.parts/Movement.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Route_Instance.parts/Portal_Instance.auto.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.parts/PackedCoord.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.parts/ResultNode.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.parts/WorkingNode.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.parts/WorkingNodeCacheData.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/CasusBelliData.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/Diplomacy.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_DiplomacyBlackboard.parts/DiplomacyBlackboard.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.parts/BaseHandler.auto.inl"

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
    udUninitializeDelegate = nullptr;
    udInitializeDelegate = nullptr;
    m_pData = nullptr;
    m_ppaaNodes = nullptr;
    m_bIsMPCacheSafe = false;
    m_bDataChangeInvalidatesCache = false;
    m_pOpen = m_pOpenTail = m_pClosed = m_pBest = nullptr;
}

// Linux XP2 RVA 0x2a50500
Instance::~Instance() { Uninitialize(); }

} // namespace GameCore::Pathfinder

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
        if (log && m_kStack.capacity() > 16) {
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
    const char * file = C6_SRC_CORE_COMMON("Pathfinder_Instance.cpp");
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
            root->m_iHeuristicCost = udHeuristic(m_iXstart, m_iYstart, m_iXdest, m_iYdest, GameCore::FixedPoint(-1));
            root->m_xTotalCost = root->m_xKnownCost.AddClamped(GameCore::FixedPoint(root->m_iHeuristicCost), nullptr);
        }
        m_pOpen = root;
        m_pOpenTail = root;
        udFunc(udNotifyList, nullptr, root, 1, m_pData);
        udFunc(udValid, nullptr, root, 0, m_pData);
        udFunc(udNotifyChild, nullptr, root, 0, m_pData);
    }
    if (udDestValid != 0 && !udDestValid(destX, destY, m_pData, this)) {
        if (udUninitializeDelegate) udUninitializeDelegate(m_pData, this);
        return false;
    }
    if (isValid(m_iXdest, m_iYdest)) {
        WorkingNode * temp = &m_ppaaNodes[m_iXdest][m_iYdest];
        if (temp->m_eListType == ListType::CVASTARLIST_CLOSED) {
            m_pBest = temp;
            if (udUninitializeDelegate) udUninitializeDelegate(m_pData, this);
            return true;
        }
    }
    int result;
    do { result = Step(); } while (result == 0);
    if (result == -1) {
        if (udUninitializeDelegate) udUninitializeDelegate(m_pData, this);
        return false;
    }
    if (udUninitializeDelegate) udUninitializeDelegate(m_pData, this);
    return true;
}

// Linux XP2 RVA 0x2a50d70
int GameCore::Pathfinder::Instance::Step() {
    m_pBest = GetBest();
    if (m_pBest) {
        CreateChildren(m_pBest);
        if (m_bAbort == true) m_pBest = nullptr;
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
    static int s_InstanceChildHexX[6] = {0, 1, 1, 0, -1, -1};
    static int s_InstanceChildHexY[6] = {1, 0, -1, -1, 0, 1};
    int x, y;
    int nodeY = node->m_iY;
    int nodeX = node->m_iX - (nodeY >= 0 ? nodeY >> 1 : (nodeY - 1) / 2);
    for (int i = 0; i < 6; ++i) {
        x = nodeX + s_InstanceChildHexX[i];
        y = yRange(nodeY + s_InstanceChildHexY[i]);
        x += y >= 0 ? y >> 1 : (y - 1) / 2;
        x = xRange(x);
        if (isValid(x, y)) {
            WorkingNode * check = &m_ppaaNodes[x][y];
            if (udFunc(udValid, node, check, 0, m_pData) > GameCore::FixedPoint(0)) {
                LinkChild(node, check);
            }
        }
        if (m_bAbort) break;
    }
    if (udNumExtraChildrenDelegate && udGetExtraChildDelegate && !m_bAbort) {
        int iExtraChildren = udNumExtraChildrenDelegate(node, this);
        for (int i = 0; i < iExtraChildren; ++i) {
            udGetExtraChildDelegate(node, i, x, y, this);
            if (isValid(x, y)) {
                WorkingNode * check = &m_ppaaNodes[x][y];
                if (udFunc(udValid, node, check, 0, m_pData) > GameCore::FixedPoint(0)) {
                    LinkChild(node, check);
                }
            }
            if (m_bAbort) return;
        }
    }
}

namespace GameCore::Pathfinder {

// Linux XP2 RVA 0x2a51490
static void PushChild(WorkingNode* parent, WorkingNode* child) {
    parent->m_apChildren.push_back(PackedCoord(
        static_cast<unsigned int>(child->m_iX), static_cast<unsigned int>(child->m_iY)));
}

} // namespace GameCore::Pathfinder

// Linux XP2 RVA 0x2a51150
void GameCore::Pathfinder::Instance::LinkChild(WorkingNode * parent, WorkingNode * child) {
    GameCore::FixedPoint known;
    bool overflow = false;
    known = parent->m_xKnownCost.AddClamped(udFunc(udCost, parent, child, 0, m_pData), &overflow);
    udFunc(udNotifyChild, parent, child, 5, m_pData);
    if (child->m_eListType == ListType::CVASTARLIST_OPEN) {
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
    if (child->m_eListType == ListType::CVASTARLIST_CLOSED) {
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
    child->m_pParent = parent;
    child->m_xKnownCost = known;
    if (udHeuristic == 0) {
        child->m_iHeuristicCost = 0;
        child->m_xTotalCost = child->m_xKnownCost;
    } else {
        GameCore::FixedPoint hexCost = known - parent->m_xKnownCost;
        child->m_iHeuristicCost = udHeuristic(child->m_iX, child->m_iY, m_iXdest, m_iYdest, hexCost);
        child->m_xTotalCost = child->m_xKnownCost.AddClamped(GameCore::FixedPoint(child->m_iHeuristicCost), nullptr);
    }
    udFunc(udNotifyChild, parent, child, 4, m_pData);
    AddToOpen(child);
    PushChild(parent, child);
}

// Linux XP2 RVA 0x2a514d0
void GameCore::Pathfinder::Instance::UpdateOpenNode(WorkingNode * node) {
    if (!node->m_pPrev || !(node->m_xTotalCost < node->m_pPrev->m_xTotalCost)) return;
    node->m_pPrev->m_pNext = node->m_pNext;
    if (node->m_pNext) node->m_pNext->m_pPrev = node->m_pPrev;
    else m_pOpenTail = node->m_pPrev;

    WorkingNode * temp = node->m_pPrev;
    while (temp && node->m_xTotalCost < temp->m_xTotalCost) temp = temp->m_pPrev;
    if (temp) {
        node->m_pNext = temp->m_pNext;
        node->m_pPrev = temp;
        if (temp->m_pNext) temp->m_pNext->m_pPrev = node;
        temp->m_pNext = node;
    } else {
        node->m_pNext = m_pOpen;
        node->m_pPrev = nullptr;
        if (node->m_pNext) node->m_pNext->m_pPrev = node;
        m_pOpen = node;
    }
}

// Linux XP2 RVA 0x2a515b0
void GameCore::Pathfinder::Instance::UpdateParents(WorkingNode * node) {
    WorkingNode * parent = node;
    GameCore::FixedPoint xKnownCost;
    while (parent) {
        int iNumChildren = static_cast<int>(parent->m_apChildren.size());
        for (int i = 0; i < iNumChildren; ++i) {
            GameCore::PlotCoord kidCoord = parent->m_apChildren[i].GetCoord();
            WorkingNode * kid = &m_ppaaNodes[kidCoord.x][kidCoord.y];
            xKnownCost = parent->m_xKnownCost.AddClamped(udFunc(udCost, parent, kid, 0, m_pData), nullptr);
            if (xKnownCost < kid->m_xKnownCost && parent->m_pParent != kid) {
                kid->m_xKnownCost = xKnownCost;
                kid->m_xTotalCost = kid->m_xKnownCost.AddClamped(GameCore::FixedPoint(kid->m_iHeuristicCost), nullptr);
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
    WorkingNode * position;
    if (!m_pOpen) {
        m_pOpen = node;
        m_pOpenTail = node;
        m_pOpen->m_pNext = nullptr;
        m_pOpen->m_pPrev = nullptr;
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
    if (std::fabs((node->m_xTotalCost - m_pOpenTail->m_xTotalCost).AsFloat()) <
        std::fabs((node->m_xTotalCost - m_pOpen->m_xTotalCost).AsFloat())) {
        WorkingNode * next = nullptr;
        position = m_pOpenTail;
        while (position) {
            if (node->m_xTotalCost < position->m_xTotalCost ||
                (node->m_xTotalCost == position->m_xTotalCost && node->m_xKnownCost < position->m_xKnownCost)) {
                next = position;
                position = position->m_pPrev;
            } else {
                if (next) {
                    next->m_pPrev = node;
                    node->m_pNext = next;
                    node->m_pPrev = position;
                    position->m_pNext = node;
                    if (!position->m_pNext) m_pOpenTail = position;
                    udFunc(udNotifyList, node->m_pPrev, node, 0, m_pData);
                } else {
                    node->m_pPrev = m_pOpenTail;
                    m_pOpenTail->m_pNext = node;
                    node->m_pNext = nullptr;
                    m_pOpenTail = node;
                    udFunc(udNotifyList, node->m_pPrev, node, 0, m_pData);
                }
                return;
            }
        }
        next->m_pPrev = node;
        node->m_pNext = next;
        node->m_pPrev = nullptr;
        m_pOpen = node;
        udFunc(udNotifyList, node->m_pNext, node, 1, m_pData);
    } else {
        WorkingNode * prev = nullptr;
        position = m_pOpen;
        while (position) {
            if (node->m_xTotalCost > position->m_xTotalCost ||
                (node->m_xTotalCost == position->m_xTotalCost && node->m_xKnownCost > position->m_xKnownCost)) {
                prev = position;
                position = position->m_pNext;
            } else {
                if (prev) {
                    prev->m_pNext = node;
                    node->m_pPrev = prev;
                    node->m_pNext = position;
                    position->m_pPrev = node;
                    if (!position->m_pNext) m_pOpenTail = position;
                    udFunc(udNotifyList, prev, node, 0, m_pData);
                } else {
                    node->m_pNext = m_pOpen;
                    m_pOpen->m_pPrev = node;
                    node->m_pPrev = nullptr;
                    m_pOpen = node;
                    udFunc(udNotifyList, node->m_pNext, node, 1, m_pData);
                }
                return;
            }
        }
        prev->m_pNext = node;
        node->m_pPrev = prev;
        node->m_pNext = nullptr;
        m_pOpenTail = node;
        udFunc(udNotifyList, prev, node, 0, m_pData);
    }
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

namespace GameCore::Pathfinder {

// Linux XP2 RVA 0x2a51d40
const ResultNode * ResultNodeArray::GetTurnDest(int iTurn) const {
    uint i = size();
    if (i == 0) return nullptr;

    uint index = i - 1;
    const ResultNode * current = &at(index);
    bool onTurn = current->m_iData2 == iTurn;
    while (index != 0) {
        --index;
        if (onTurn && at(index).m_iData2 > iTurn) return current;
        current = &at(index);
        onTurn = current->m_iData2 == iTurn;
    }
    return onTurn ? current : nullptr;
}

} // namespace GameCore::Pathfinder

// Linux XP2 RVA 0x2a50910
void GameCore::Pathfinder::Instance::GetLock() { m_kLock.Enter(); }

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
