#include "Serialization/FieldStreams.inl"
#include "FixedPointT.inl"
#include "GameCore/Map/River/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Functions.hpp"
#include "GameCore/Game/Functions.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Configuration/Game/Instance.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Definition/RandomEvent.hpp"
#include "GameCore/Game/RandomEvents.hpp"
#include "GameCore/Map/Player/Visibility/Manager.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.hpp"
#include "GameCore/Reporting/Value.hpp"

namespace GameCore::Map {

// Linux XP2 RVA 0x2d61470
int River::Instance::GetID() const {
    return m_iRiverID;
}

// Linux XP2 RVA 0x2d66ff0
GameCore::NamedRiverTypes River::Instance::GetType() const {
    return m_eRiver;
}

// Linux XP2 RVA 0x2d67020
void River::Instance::SetType(GameCore::NamedRiverTypes eType) {
    m_eRiver = eType;
}

// Linux XP2 RVA 0x2de9d20
uint River::Instance::GetNumFloods() const {
    return m_aFloods.size();
}

// Linux XP2 RVA 0x2d67000
GameCore::CivilizationTypes River::Instance::GetDiscoveringCiv() const {
    return static_cast<CivilizationTypes>(m_uiDiscoveringCivHash);
}

// Linux XP2 RVA 0x2d67030
void River::Instance::SetDiscoveringCiv(GameCore::CivilizationTypes eCiv) {
    m_uiDiscoveringCivHash = static_cast<uint>(eCiv);
}

// Linux XP2 RVA 0x2d67010
const String::Basic & River::Instance::GetCustomName() const {
    return m_szCustomName;
}

// Linux XP2 RVA 0x2de9d90
const GameCore::Map::River::FloodPeriodVector & River::Instance::GetFloodPeriods() const {
    return m_floodPeriodsBySeverity;
}

// Linux XP2 RVA 0x2d724f0
const GameCore::Map::River::PlotIndexVector & River::Instance::GetPlots() const {
    return m_aPlotIndices;
}

// Linux XP2 RVA 0x2d72510
GameCore::Map::River::PlotIndexVector & River::Instance::EditPlots() {
    return m_aPlotIndices;
}

// Linux XP2 RVA 0x21d5a00
const GameCore::Map::River::PlotIndexVector & River::Instance::GetRiverFloodplains() const {
    return m_aFloodplainIndices;
}

// Linux XP2 RVA 0x2a13660
const GameCore::Map::River::PlotIndexVector & River::Instance::GetFloodplains() const {
    return m_aFloodplainIndices;
}

// Linux XP2 RVA 0x2de9cf0
const GameCore::Map::River::PlotIndexPairVector & River::Instance::GetEdges() const {
    return m_aRiverEdgeList;
}

// Linux XP2 RVA 0x2d61460
int River::Instance::GetEdgeCount() const {
    return m_aRiverEdgeList.size();
}

} // namespace GameCore::Map

namespace GameCore::Map {

// Linux XP2 RVA 0x2d67040
void River::Instance::SetCustomName(const String::Basic & kStr) {
    m_szCustomName = kStr;
}

} // namespace GameCore::Map

namespace GameCore::Map::River {

const int RiverInstance_CurrentVersion = 4;

// Linux XP2 RVA 0x2de40d0
void Instance::StoreRiverFloodingData() {
    const auto& randomEvents = Game::RandomEvents::Get();
    const FixedPointT<8> expectedTurns(randomEvents.GetExpectedGameTurns());
    const auto realism = Context::Globals::GetConfiguration()->GetRealism();
    const FixedPointT<8> zero(0);
    const auto& definitions = Definitions::GetRandomEventDefinitions();
    auto it = definitions.begin();
    const auto end = definitions.end();
    for (; it != end; ++it) {
        if (!*it || (*it)->GetEffectOperatorTypeHash() != 0x4916dab4u) continue;
        const int severity = (*it)->GetSeverity();
        while (severity >= static_cast<int>(m_floodPeriodsBySeverity.size())) {
            m_floodPeriodsBySeverity.push_back(FixedPointT<8>(-1));
            m_floodChanceBySeverity.push_back(FixedPointT<8>(0));
        }
        const float frequency = randomEvents.GetFrequency(realism,
            static_cast<RandomEventTypes>((*it)->GetCollectionIndex()));
        if (!(frequency > 0.0f)) continue;
        const FixedPointT<8> frequencyFixed(frequency);
        m_floodPeriodsBySeverity[severity] = expectedTurns / frequencyFixed;
        const FixedPointT<8> hundred(100);
        m_floodChanceBySeverity[severity] = m_floodPeriodsBySeverity[severity] / hundred;
    }
}

// Linux XP2 RVA 0x2de4080
int Instance::GetFloods(RandomEventSeverityTypes eSeverity) const {
    int count = 0;
    for (const auto& event : m_aFloods)
        if (static_cast<int>(eSeverity) < 0 || event.m_eSeverity == eSeverity) ++count;
    return count;
}

// Linux XP2 RVA 0x2de4450
bool Instance::IsFlooded(FloodInfo * pkFloodInfo) const {
    if (m_aFloods.empty()) return false;
    const int turn = Game::GetInstance().GetCurrentGameTurn();
    const auto& event = m_aFloods.back();
    const int end = static_cast<int>(static_cast<uint>(event.m_iTurn) + event.m_iDuration);
    if (end <= turn) return false;
    if (pkFloodInfo) *pkFloodInfo = event;
    return true;
}

// Linux XP2 RVA 0x2de9d00
bool Instance::IsFloodable() const {
    bool floodable = false;
    if (m_eRiver != NamedRiverTypes{-1})
        floodable = m_aFloodplainIndices.size() != 0;
    return floodable;
}

// Linux XP2 RVA 0x2de4640
bool Instance::IsPlotInFloodplain(int iPlotIndex) const {
    return eastl::find(m_aFloodplainIndices.begin(), m_aFloodplainIndices.end(), iPlotIndex) != m_aFloodplainIndices.end();
}

// Linux XP2 RVA 0x2de48d0
int Instance::ValidatePlotInRiver(int iPlotIndex) const {
    auto it = m_aPlotIndices.begin();
    const auto end = m_aPlotIndices.end();
    for (; it != end; ++it)
        if (*it == iPlotIndex) return 1;
    return 0;
}

// Linux XP2 RVA 0x2de9d30
bool Instance::IsPlotFloodable(int plotIndex) const {
    if (!IsFloodable()) return false;
    auto it = m_aFloodplainIndices.begin();
    const auto end = m_aFloodplainIndices.end();
    for (; it != end && *it != plotIndex; ++it) {}
    return it != m_aFloodplainIndices.end();
}

// Linux XP2 RVA 0x2de4730
bool Instance::IsEdgeInRiver(int iPlotIndex, DirectionTypes eDirection) const {
    return IsEdgeInRiver(iPlotIndex, Map::Get().GetAdjacentPlotIndex(iPlotIndex, eDirection));
}

// Linux XP2 RVA 0x2de4800
int Instance::GetRiverEdgeIndex(int iPlotIndex, DirectionTypes eDirection) const {
    return GetRiverEdgeIndex(iPlotIndex, Map::Get().GetAdjacentPlotIndex(iPlotIndex, eDirection));
}

// Linux XP2 RVA 0x2de4920
bool Instance::InsertEdge(int iPlotIndex, DirectionTypes eDirection, int iIndex) {
    return InsertEdge(iPlotIndex, Map::Get().GetAdjacentPlotIndex(iPlotIndex, eDirection), iIndex);
}

// Linux XP2 RVA 0x2de4b10
bool Instance::RemoveEdge(int iPlotIndex, DirectionTypes eDirection) {
    return RemoveEdge(iPlotIndex, Map::Get().GetAdjacentPlotIndex(iPlotIndex, eDirection));
}

// Linux XP2 RVA 0x2de4760
bool Instance::IsEdgeInRiver(int iPlotIndex1, int iPlotIndex2) const {
    if (!IsPlotInRiver(iPlotIndex1) || !IsPlotInRiver(iPlotIndex2)) return false;
    for (auto edge : m_aRiverEdgeList) {
        if ((edge.x == iPlotIndex1 && edge.y == iPlotIndex2) ||
            (edge.x == iPlotIndex2 && edge.y == iPlotIndex1)) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2de4830
int Instance::GetRiverEdgeIndex(int iPlotIndex1, int iPlotIndex2) const {
    if (!IsPlotInRiver(iPlotIndex1) || !IsPlotInRiver(iPlotIndex2)) return -1;
    int index = 0;
    for (auto edge : m_aRiverEdgeList) {
        if ((edge.x == iPlotIndex1 && edge.y == iPlotIndex2) ||
            (edge.x == iPlotIndex2 && edge.y == iPlotIndex1)) return index;
        ++index;
    }
    return -1;
}

// Linux XP2 RVA 0x2de4960
bool Instance::InsertEdge(int iPlotIndex1, int iPlotIndex2, int iIndex) {
    if (IsEdgeInRiver(iPlotIndex1, iPlotIndex2)) return false;
    PlotCoord edge(iPlotIndex1, iPlotIndex2);
    int index = m_aRiverEdgeList.size();
    m_aRiverEdgeList.push_back(edge);
    if (index > iIndex) {
        for (; index > iIndex; --index) m_aRiverEdgeList[index] = m_aRiverEdgeList[index - 1];
        m_aRiverEdgeList[iIndex] = edge;
    }
    RebuildPlotList();
    return true;
}

// Linux XP2 RVA 0x2de4a90
bool Instance::RemoveEdge(int iPlotIndex1, int iPlotIndex2) {
    for (auto it = m_aRiverEdgeList.begin(); it != m_aRiverEdgeList.end(); ++it) {
        if ((it->x == iPlotIndex1 && it->y == iPlotIndex2) ||
            (it->x == iPlotIndex2 && it->y == iPlotIndex1)) {
            m_aRiverEdgeList.erase(it);
            RebuildPlotList();
            return true;
        }
    }
    return false;
}

// Linux XP2 RVA 0x2de4a10
void Instance::RebuildPlotList() {
    m_aPlotIndices.clear();
    for (auto edge : m_aRiverEdgeList) {
        AddPlot(edge.x);
        AddPlot(edge.y);
    }
}

// Linux XP2 RVA 0x2de4b40
bool Instance::AddPlot(int iPlotIndex) {
    auto it = eastl::find(m_aPlotIndices.begin(), m_aPlotIndices.end(), iPlotIndex);
    if (it != m_aPlotIndices.end()) return false;
    m_aPlotIndices.push_back(iPlotIndex);
    return true;
}

// Linux XP2 RVA 0x2de4ba0
bool Instance::RemovePlot(int iPlotIndex) {
    auto it = eastl::find(m_aPlotIndices.begin(), m_aPlotIndices.end(), iPlotIndex);
    if (it == m_aPlotIndices.end()) return false;
    m_aPlotIndices.erase(it);
    return true;
}

// Linux XP2 RVA 0x2de3ee0
void Instance::Write(Serialization::OStream& out) const {
    out << RiverInstance_CurrentVersion;
    out << m_eRiver;
    out << m_iRiverID;
    out << m_aPlotIndices;
    out << m_aFloodplainIndices;
    out << m_uiDiscoveringCivHash;
    out << m_szCustomName;
    out << m_aFloods;
    out << m_aRiverEdgeList;
    out << m_floodPeriodsBySeverity;
    out << m_floodChanceBySeverity;
}

// Linux XP2 RVA 0x2de3fa0
void Instance::Read(Serialization::IStream& in) {
    int version;
    in >> version;
    in >> m_eRiver;
    in >> m_iRiverID;
    in >> m_aPlotIndices;
    in >> m_aFloodplainIndices;
    in >> m_uiDiscoveringCivHash;
    in >> m_szCustomName;
    in >> m_aFloods;
    if (version >= 4) in >> m_aRiverEdgeList;
    Serialization::ReadVersioned(in, m_floodPeriodsBySeverity, version, 2, m_floodPeriodsBySeverity);
    Serialization::ReadVersioned(in, m_floodChanceBySeverity, version, 2, m_floodChanceBySeverity);
}

// Linux XP2 RVA 0x2de4290
void Instance::SetFlooded(const Flood& kFlood) {
    m_aFloods.push_back(kFlood);
    if (Context::Globals::IsGenerating()) return;

    const auto& map = Map::GetInstance();
    auto it = m_aFloodplainIndices.begin();
    const auto end = m_aFloodplainIndices.end();
    for (; it != end; ++it) {
        const int plot = *it;
        Reporting::Event::Type type(0xfc5eac6eu, 0x1c8fa8d7u);
        const PlotCoord location = map.GetPlotXY(plot);
        Reporting::Value locationValue(0x8c468e3cu, location);
        Reporting::Value floodedValue(0x15808e44u, true);
        const auto& playerVisibility = Context::Globals::GetMap()->GetPlayerVisibility();
        const auto& visibility = playerVisibility.GetVisibility(Context::Globals::GetLocalObserver());
        Reporting::Value revealedValue(0xf36f4928u, static_cast<int>(visibility.GetRevealedState(plot)));
        Reporting::Value mitigatedValue(0x892b274au, static_cast<int>(kFlood.m_bMitigated));
        Reporting::Event::Send(type, locationValue, floodedValue, revealedValue, mitigatedValue);
    }
}

// Linux XP2 RVA 0x2de44b0
void Instance::DoTurn(int iCurrentTurn) {
    if (m_aFloods.empty()) return;
    const auto& flood = m_aFloods.back();
    if (flood.m_iTurn + flood.m_iDuration != iCurrentTurn) return;

    const auto& map = Map::GetInstance();
    auto it = m_aFloodplainIndices.begin();
    const auto end = m_aFloodplainIndices.end();
    for (; it != end; ++it) {
        const int plot = *it;
        Reporting::Event::Type type(0xfc5eac6eu, 0x1c8fa8d7u);
        const PlotCoord location = map.GetPlotXY(plot);
        Reporting::Value locationValue(0x8c468e3cu, location);
        Reporting::Value floodedValue(0x15808e44u, false);
        const auto& playerVisibility = Context::Globals::GetMap()->GetPlayerVisibility();
        const auto& visibility = playerVisibility.GetVisibility(Context::Globals::GetLocalObserver());
        Reporting::Value revealedValue(0xf36f4928u, static_cast<int>(visibility.GetRevealedState(plot)));
        Reporting::Event::Send(type, locationValue, floodedValue, revealedValue);
    }
}

} // namespace GameCore::Map::River
