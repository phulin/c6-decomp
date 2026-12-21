#include "Serialization/HeapMemoryOStream.hpp"
#include "Serialization/MemoryIStream.hpp"
#include "Serialization/FieldStreams.inl"
#include "FAutoVariableAccess.inl"
#include "FAutoVariableDestructor.inl"
#include "GameCore/Trade/Edge.hpp"
#include "FAutoArchive.hpp"
#include "GameCore/Boost/Manager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Map/Route/Builder.hpp"
#include "GameCore/Pathfinder/ResultNodeArray.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameCore/Unit/Operations/MakeTradeRoute.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"
#include "GameCore/Map/Functions.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Pathfinder/ResultNode.hpp"
#include "GameCore/PlotCoord.hpp"

namespace GameCore::Trade {

// Linux XP2 RVA 0x2bf9570
FAutoArchive & Edge::GetAutoArchive() { return m_syncArchive; }

// Linux XP2 RVA 0x2bf8c30
Edge::~Edge() = default;

// Linux XP2 RVA 0x2bf9100
GameCore::Trade::Edge & Edge::operator=(const GameCore::Trade::Edge & other) { return Assign(other); }

} // namespace GameCore::Trade

// Linux XP2 RVA 0x2bfcc80
int GameCore::Trade::Edge::GetID() { return m_iID.get(); }

namespace GameCore::Trade {

// Linux XP2 RVA 0x2bf84e0
void Edge::AttachAutoArchive() {
    m_syncArchive.SetID(Player::ComponentID(PlayerTypes::NO_PLAYER, m_iID.get(), Player::ComponentID::GAME_TRADEEDGE).GetBits());
}

// Linux XP2 RVA 0x2bf91c0
bool Edge::IsValid() const {
    return m_iID.get() != -1 && m_kFromVertex.get().IsValid() && m_kToVertex.get().IsValid();
}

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
    m_bHasActiveRoute = true;
    m_iPathTraversalIndex = 0;
    m_bPathTraversalGoingForward = true;
    ++m_iRoutesStarted.edit();
}

// Linux XP2 RVA 0x2bf9400
void Edge::RemoveCurrentRoute() {
    if (!m_bHasActiveRoute.get()) return;
    m_bHasActiveRoute = false;
    ++m_iRoutesCompleted.edit();
}

// Linux XP2 RVA 0x2bf9460
void Edge::AddNewPath(const PlotIndexArray & pathPlots) {
    m_vMostRecentPath.edit().clear();
    m_vMostRecentPath = pathPlots;
}

// Linux XP2 RVA 0x2bf94a0
void Edge::AddNewPathFromCacheResult(const Pathfinder::ResultNodeArray & kReversePath) {
    auto& path = m_vMostRecentPath.edit();
    path.clear();
    if (kReversePath.size() < 2) return;
    path.reserve(kReversePath.size());
    const auto& map = Map::GetInstance();
    for (auto i = kReversePath.size(); i > 0; --i) {
        const auto location = kReversePath.at(i - 1).GetLocation();
        if (map.IsPlot(location)) path.push_back(map.GetPlotIndex(location));
    }
}

// Linux XP2 RVA 0x2bf9210
int Edge::AdvancePathToNextPlot() {
    if (!IsValid() || !m_bHasActiveRoute.get()) return -1;
    const auto& path = m_vMostRecentPath.get();
    if (path.empty() || m_iPathTraversalIndex.get() < 0) return -1;
    if (static_cast<unsigned>(m_iPathTraversalIndex.get()) == path.size() - 1)
        m_bPathTraversalGoingForward = false;
    if (!m_iPathTraversalIndex.get()) m_bPathTraversalGoingForward = true;
    m_iPathTraversalIndex = m_iPathTraversalIndex.get() + (m_bPathTraversalGoingForward.get() ? 1 : -1);
    return path.at(m_iPathTraversalIndex.get());
}

// Linux XP2 RVA 0x2bf8150
void Edge::Write(Serialization::OStream& out) const {
    out << 3 << m_iID << m_kMostRecentRoute << m_bHasActiveRoute << m_iRoutesStarted
        << m_iRoutesCompleted << m_vMostRecentPath << m_iPathTraversalIndex
        << m_bPathTraversalGoingForward << m_kFromVertex << m_kToVertex;
}

// Linux XP2 RVA 0x2bf9110
Edge& Edge::Assign(const Edge& rhs) {
    Serialization::HeapMemoryOStream<Platform::c_eMPoolGameCore, 0, 1024> out;
    rhs.Write(out);
    Serialization::MemoryIStream in;
    const auto* bytes = out.GetBytes();
    in.Open(bytes, out.GetOffset());
    Read(in);
    return *this;
}

} // namespace GameCore::Trade
