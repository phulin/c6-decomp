#include "CivTech/Libs/Serialization/Common/Serialization_HeapStreams.parts/HeapMemoryOStream.inl"
#include "Reconstruction/inc/c6elems.hpp"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Reconstruction/inc/Serialization/MemoryIStream.hpp"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.parts/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate1.inl"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "Reconstruction/inc/AutoVariable/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Boost_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Route_Builder.h"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Route.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_MakeTradeRoute.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiScoutUse.h"
#include "au/GameCore/Trade/Edge.cpp.h"

namespace GameCore::Trade {

// Linux XP2 RVA 0x2bf83c0
void Edge::Read(Serialization::IStream& loadFrom) {
    int iVersion;
    loadFrom >> iVersion;
    loadFrom >> m_iID;
    loadFrom >> m_kMostRecentRoute;
    loadFrom >> m_bHasActiveRoute;
    loadFrom >> m_iRoutesStarted;
    loadFrom >> m_iRoutesCompleted;
    loadFrom >> m_vMostRecentPath;
    if (iVersion == 2) {
        PlotIndexFixedArray kCachingJobResult;
        Serialization::ReadVersioned(loadFrom, kCachingJobResult, iVersion, 2, kCachingJobResult);
    }
    loadFrom >> m_iPathTraversalIndex;
    loadFrom >> m_bPathTraversalGoingForward;
    loadFrom >> m_kFromVertex;
    loadFrom >> m_kToVertex;
}

// Linux XP2 RVA 0x2bf8780
Edge::Edge()
    : m_syncArchive(*this, AutoVariableString("Trade::Edge"), AutoVariable::GetSyncManager()),
      m_iID(AutoVariableString("m_iID"), m_syncArchive, -1, false),
      m_kMostRecentRoute(AutoVariableString("m_kMostRecentRoute"), m_syncArchive),
      m_bHasActiveRoute(AutoVariableString("m_bHasActiveRoute"), m_syncArchive, false, false),
      m_iRoutesStarted(AutoVariableString("m_iRoutesStarted"), m_syncArchive, 0, false),
      m_iRoutesCompleted(AutoVariableString("m_iRoutesCompleted"), m_syncArchive, 0, false),
      m_vMostRecentPath(AutoVariableString("m_vMostRecentPath"), m_syncArchive),
      m_iPathTraversalIndex(AutoVariableString("m_iPathTraversalIndex"), m_syncArchive, 0, false),
      m_bPathTraversalGoingForward(AutoVariableString("m_bPathTraversalGoingForward"), m_syncArchive, false, false),
      m_kFromVertex(AutoVariableString("m_kFromVertex"), m_syncArchive),
      m_kToVertex(AutoVariableString("m_kToVertex"), m_syncArchive) {
    m_kFromVertex.SetDeltaDesyncCallback(
        fastdelegate::FastDelegate1<FAutoVariableBase*, void>(&Manager::EdgeVertexesChanged));
    m_kToVertex.SetDeltaDesyncCallback(
        fastdelegate::FastDelegate1<FAutoVariableBase*, void>(&Manager::EdgeVertexesChanged));
}

// Linux XP2 RVA 0x2bf8cc0
Edge::Edge(const GameCore::Trade::Edge& rhs)
    : m_syncArchive(*this, AutoVariableString("Trade::Edge"), AutoVariable::GetSyncManager()),
      m_iID(AutoVariableString("m_iID"), m_syncArchive, -1, false),
      m_kMostRecentRoute(AutoVariableString("m_kMostRecentRoute"), m_syncArchive),
      m_bHasActiveRoute(AutoVariableString("m_bHasActiveRoute"), m_syncArchive, false, false),
      m_iRoutesStarted(AutoVariableString("m_iRoutesStarted"), m_syncArchive, 0, false),
      m_iRoutesCompleted(AutoVariableString("m_iRoutesCompleted"), m_syncArchive, 0, false),
      m_vMostRecentPath(AutoVariableString("m_vMostRecentPath"), m_syncArchive),
      m_iPathTraversalIndex(AutoVariableString("m_iPathTraversalIndex"), m_syncArchive, 0, false),
      m_bPathTraversalGoingForward(AutoVariableString("m_bPathTraversalGoingForward"), m_syncArchive, false, false),
      m_kFromVertex(AutoVariableString("m_kFromVertex"), m_syncArchive),
      m_kToVertex(AutoVariableString("m_kToVertex"), m_syncArchive) {
    *this = rhs;
}

} // namespace GameCore::Trade

namespace GameCore::Trade {

// Linux XP2 RVA 0x2bf92f0
void Edge::Initialize(int iID, const Vertex & fromVertex, const Vertex & toVertex) {
    m_iID = iID;
    m_kFromVertex = fromVertex;
    m_kToVertex = toVertex;
    AttachAutoArchive();
}

// Linux XP2 RVA 0x2bf9350
void Edge::AddNewRoute(const Route & tradeRoute) {
    if (m_bHasActiveRoute.get()) return;
    m_kMostRecentRoute = tradeRoute;
    m_iPathTraversalIndex = 0;
    m_bHasActiveRoute = true;
    m_bPathTraversalGoingForward = true;
    ++m_iRoutesStarted;
}

// Linux XP2 RVA 0x2bf9400
void Edge::RemoveCurrentRoute() {
    if (!m_bHasActiveRoute.get()) return;
    m_bHasActiveRoute = false;
    ++m_iRoutesCompleted;
}

// Linux XP2 RVA 0x2bf94a0
void Edge::AddNewPathFromCacheResult(const Pathfinder::ResultNodeArray & kReversePath) {
    auto& path = m_vMostRecentPath.edit();
    path.clear();
    if (kReversePath.size() <= 1) return;
    path.reserve(kReversePath.size() - 1);
    const auto& map = Map::GetInstance();
    for (int i = static_cast<int>(kReversePath.size() - 1); i >= 0; --i) {
        const auto location = kReversePath.at(i).GetLocation();
        if (map.IsPlot(location)) path.push_back(map.GetPlotIndex(location));
    }
}

// Linux XP2 RVA 0x2bf9210
int Edge::AdvancePathToNextPlot() {
    if (!IsValid() || !m_bHasActiveRoute.get()) return -1;
    if (m_vMostRecentPath.get().empty() || m_iPathTraversalIndex.get() < 0) return -1;
    if (static_cast<unsigned>(m_iPathTraversalIndex.get()) == m_vMostRecentPath.get().size() - 1)
        m_bPathTraversalGoingForward = false;
    if (!m_iPathTraversalIndex.get()) m_bPathTraversalGoingForward = true;
    const int pathDelta = m_bPathTraversalGoingForward.get() ? 1 : -1;
    m_iPathTraversalIndex += pathDelta;
    return m_vMostRecentPath.get().at(m_iPathTraversalIndex.get());
}

// Linux XP2 RVA 0x2bf8150
void Edge::Write(Serialization::OStream& out) const {
    const int version = 3;
    out << version;
    out << m_iID;
    out << m_kMostRecentRoute;
    out << m_bHasActiveRoute;
    out << m_iRoutesStarted;
    out << m_iRoutesCompleted;
    out << m_vMostRecentPath;
    out << m_iPathTraversalIndex;
    out << m_bPathTraversalGoingForward;
    out << m_kFromVertex;
    out << m_kToVertex;
}

// Linux XP2 RVA 0x2bf9110
Edge& Edge::Assign(const Edge& rhs) {
    Serialization::HeapMemoryOStream<Platform::c_eMPoolGameCore, 0, 1024> out;
    rhs.Write(out);
    Serialization::MemoryIStream in;
    in.Open(out.GetBytes(), out.GetOffset());
    Read(in);
    return *this;
}

} // namespace GameCore::Trade

#include "Reconstruction/inc/AutoVariableBodies.hpp"

namespace GameCore::Trade {
Edge::~Edge() = default;
}
